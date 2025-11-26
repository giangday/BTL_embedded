#include <Arduino.h>
#include "Config.h"
#include "Storage.h"
#include "Sensors.h"
#include "Network.h"
#include "Firebase.h"
#include <WiFi.h>

// --- Task Handles ---
TaskHandle_t hWiFiTask;
TaskHandle_t hSensorTask;
TaskHandle_t hFirebasePullTask;
TaskHandle_t hFirebasePushTask;
TaskHandle_t hControlTask;
// --- TASK 1: Check Connect & Auto Reconnect ---
void wifiTask(void *pvParam) {
    bool isConnected = false;
    
    Serial.print("Connecting to WiFi: ");
    Serial.println(sysConfig.wifi_ssid);

    // 1. Khởi tạo WiFi
    WiFi.mode(WIFI_STA);
    WiFi.begin(sysConfig.wifi_ssid.c_str(), sysConfig.wifi_pass.c_str());
    
    // Đợi 1 chút cho stack ổn định
    vTaskDelay(pdMS_TO_TICKS(100)); 

    // 2. Khởi tạo WebServer
    initNetwork(); 
    
    while(1) {
        // Kiểm tra trạng thái
        if (WiFi.status() == WL_CONNECTED) {
            // Nếu vừa mới kết nối thành công (trước đó chưa có)
            if (!isConnected) {
                isConnected = true;
                Serial.println("\n\n==================================");
                Serial.println(">>> WiFi Connected!");
                Serial.print(">>> IP Address: "); Serial.println(WiFi.localIP());
                Serial.println(">>> Web Interface Ready.");
                Serial.println("==================================\n");
            }
        } else {
            // Nếu đang mất kết nối
            if (isConnected) {
                isConnected = false;
                Serial.println("\n>>> WiFi Lost! Retrying...");
            } else {
                // Đang trong quá trình thử kết nối (chưa thành công lần nào)
                Serial.print("."); 
            }
            
            // Thử kết nối lại (nhưng không gọi liên tục gây nghẽn)
            // WiFi.reconnect(); // ESP32 tự động reconnect, không cần gọi hàm này liên tục
        }
        
        // Kiểm tra mỗi 1 giây (thay vì 5s để phản hồi nhanh hơn)
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

// --- TASK 2: Đọc cảm biến & Lưu vào Buffer ---
void sensorReaderTask(void *pvParam) {
    while(1) {
        // Biến lưu giá trị mới
        float t_new = 0.0, h_new = 0.0;
        int s_new;
        
        // 1. ĐỌC NHIỆT ĐỘ - ĐỘ ẨM TỪ GPIO 15
        // Gọi hàm đọc từ Sensors.cpp
        if (readDHT(&t_new, &h_new)) {
            // Đọc thành công thì mới dùng giá trị này
        } else {
            // Đọc lỗi: Giữ nguyên giá trị cũ hoặc gán giá trị báo lỗi
            // Ở đây ta tạm lấy lại giá trị cũ trong buffer để không bị về 0
            if (xSemaphoreTake(dataMutex, portMAX_DELAY) == pdTRUE) {
                t_new = currentData.temp;
                h_new = currentData.hum;
                xSemaphoreGive(dataMutex);
            }
        }

        // 2. ĐỌC ĐỘ ẨM ĐẤT (Giữ nguyên giả lập hoặc đọc thật tùy bạn)
        // Nếu muốn đọc thật từ chân SOIL_PIN (ADC):
        // int raw = analogRead(SOIL_PIN);
        // s_new = map(raw, 4095, 0, 0, 100); 
        
        // Code giả lập Đất (giữ nguyên như bạn yêu cầu):
        static int simSoil = 30; static int dir = 5;
        simSoil += dir; 
        if(simSoil>=100) dir=-5; if(simSoil<=20) dir=5;
        s_new = simSoil;

        // --- KHÓA MUTEX ĐỂ GHI BUFFER ---
        if (xSemaphoreTake(dataMutex, portMAX_DELAY) == pdTRUE) {
            currentData.temp = t_new;
            currentData.hum = h_new;
            currentData.soil = s_new;
            xSemaphoreGive(dataMutex); // Mở khóa

            Serial.printf("[Sensor] Temp:%.1f Hum:%.1f Soil:%d%%\n", t_new, h_new, s_new);
        }
        
        // Đọc mỗi 2 giây (DHT11 rất chậm, không nên đọc nhanh hơn 2s)
        vTaskDelay(pdMS_TO_TICKS(5000)); 
    }
}



// --- TASK 3: Đồng bộ Firebase (Gửi Data & Nhận Relay) ---
void firebasePullTask(void *pvParam) {
    // Đợi WiFi ổn định
    vTaskDelay(pdMS_TO_TICKS(5000));

    while(1) {
        if (WiFi.status() == WL_CONNECTED) {
            // Hàm này đã có logic đọc JSON và gọi controlRelay
            firebaseGetConfig(); 
        }
        // Chu kỳ Pull: 1 giây
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}


void firebasePushTask(void *pvParam) {
    // Đợi WiFi ổn định
    vTaskDelay(pdMS_TO_TICKS(5000));

    while(1) {
        if (WiFi.status() == WL_CONNECTED) {
            // Cần khóa Mutex để đảm bảo khi đang gửi thì sensor không được ghi đè
            if (xSemaphoreTake(dataMutex, portMAX_DELAY) == pdTRUE) {
                // Gọi hàm gửi data (Hàm này đọc từ currentData global)
                firebasePushData(); 
                // Mở khóa
                xSemaphoreGive(dataMutex);
            }
        }
        
        // Chu kỳ Push: 10 giây
       vTaskDelay(pdMS_TO_TICKS(sysConfig.data_cycle));
    }
}



// --- TASK 4: Điều khiển thiết bị (Logic Auto & Nút bấm) ---
void controlTask(void *pvParam) {
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    int lastState = HIGH;

    while(1) {
        // 1. Xử lý Nút bấm
        int btnState = digitalRead(BUTTON_PIN);
        if (btnState == LOW && lastState == HIGH) {
            vTaskDelay(pdMS_TO_TICKS(50)); // Debounce
            if(digitalRead(BUTTON_PIN) == LOW) {
                toggleRelay(); // Hàm này đã có mutex hoặc atomic bên trong
                needPushToFirebase = true; // Báo flag đẩy ngay
                Serial.println(">>> Button Pressed");
            }
        }
        lastState = btnState;

        // 2. Xử lý Logic Auto (Tưới tự động)
        // Cần khóa Mutex khi đọc soil để so sánh
        int currentSoil;
        if (xSemaphoreTake(dataMutex, portMAX_DELAY) == pdTRUE) {
            currentSoil = currentData.soil;
            xSemaphoreGive(dataMutex);
        }

        if (sysConfig.auto_enable) {
            if (currentSoil < sysConfig.soil_min && !currentData.relay_state) {
                 controlRelay(true);
                 needPushToFirebase = true;
            } else if (currentSoil >= sysConfig.soil_max && currentData.relay_state) {
                 controlRelay(false);
                 needPushToFirebase = true;
            }
        }

        vTaskDelay(pdMS_TO_TICKS(100)); // Chu kỳ quét nút bấm nhanh (100ms)
    }
}

void setup() {
    Serial.begin(115200);
    
    initStorage(); 
    loadConfig();
    initSensors();
    

    // --- TẠO CÁC TASK ---
    xTaskCreatePinnedToCore(wifiTask, "WiFiTask", 4096, NULL, 1, &hWiFiTask, 0);

    xTaskCreatePinnedToCore(sensorReaderTask, "SensorRead", 4096, NULL, 2, &hSensorTask, 1);
    xTaskCreatePinnedToCore(firebasePullTask, "FBPull", 6144, NULL, 2, &hFirebasePullTask, 1);
    xTaskCreatePinnedToCore(firebasePushTask, "FBPush", 6144, NULL, 2, &hFirebasePushTask, 1);
    xTaskCreatePinnedToCore(controlTask, "Control", 4096, NULL, 3, &hControlTask, 1);
}

void loop() {
    // WebServer cần handleClient liên tục
    handleNetworkLoop();
    vTaskDelay(10);
}