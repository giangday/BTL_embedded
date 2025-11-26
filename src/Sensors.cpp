#include "Sensors.h"

DHT dht(DHT_PIN, DHT_TYPE); 
SensorData currentData = {0, 0, 0, false};
bool needPushToFirebase = false; // Khởi tạo cờ

void initSensors() {
    pinMode(RELAY_PIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    digitalWrite(RELAY_PIN, LOW); 
    dht.begin();
    srand(time(NULL));
}

bool readDHT(float *t, float *h) {
    float temp = dht.readTemperature();
    float hum = dht.readHumidity();

    // Kiểm tra nếu đọc lỗi (trả về Not a Number)
    if (isnan(temp) || isnan(hum)) {
        ESP_LOGE("SENSOR", "Failed to read from DHT sensor!");
        return false;
    }
    
    *t = temp;
    *h = hum;
    return true;
}


// Hàm điều khiển Relay
void controlRelay(bool state) {
    if (currentData.relay_state != state) {
        currentData.relay_state = state;
        digitalWrite(RELAY_PIN, state ? HIGH : LOW);
        Serial.printf(">>> Relay set to: %d\n", state);
    }
}

// Logic tự động
void autoControlLogic() {
    if (!sysConfig.auto_enable) return;

    bool newState = currentData.relay_state;
    
    if (currentData.soil < sysConfig.soil_min) newState = true;       // Đất khô -> Bơm
    else if (currentData.soil >= sysConfig.soil_max) newState = false; // Đất ẩm -> Tắt
    
    // Nếu trạng thái thay đổi do Auto, ta cũng cần báo lên Firebase
    if (newState != currentData.relay_state) {
        controlRelay(newState);
        needPushToFirebase = true; // Báo để push lên Web ngay
    }
}

void toggleRelay() {
    controlRelay(!currentData.relay_state);
}