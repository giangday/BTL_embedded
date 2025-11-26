#include "Firebase.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "Sensors.h"

void firebasePushData() {
    if (WiFi.status() != WL_CONNECTED) return;

    HTTPClient http;
    String url = String(FIREBASE_HOST) + "/devices/" + sysConfig.device_id + "/status.json?auth=" + FIREBASE_AUTH;
    
    http.begin(url);
    http.addHeader("Content-Type", "application/json");

    JsonDocument doc;
    // Push dữ liệu cảm biến (1 chiều)
    doc["temp"] = currentData.temp;
    doc["humi"] = currentData.hum;
    doc["soil"] = currentData.soil;
    
    // Push trạng thái hiện tại (để đồng bộ hiển thị)
    // doc["relay_state"] = currentData.relay_state ? 1 : 0;
    // doc["led_state"] = currentData.relay_state ? 1 : 0; // LED theo Relay
    doc["wifi_state"] = WiFi.RSSI(); // Gửi cường độ sóng làm trạng thái WiFi

    String jsonStr;
    serializeJson(doc, jsonStr);

    int httpCode = http.PATCH(jsonStr);
    if(httpCode > 0) {
        Serial.printf("[Firebase] Push OK: %d\n", httpCode);
    } else {
        Serial.printf("[Firebase] Push Error: %s\n", http.errorToString(httpCode).c_str());
    }
    http.end();
}

void firebaseGetConfig() {
    if (WiFi.status() != WL_CONNECTED) return;

    HTTPClient http;
    // Đọc toàn bộ node device/{id}.json
    String url = String(FIREBASE_HOST) + "/devices/" + sysConfig.device_id + ".json?auth=" + FIREBASE_AUTH;
    
    http.begin(url);
    int httpCode = http.GET();

    if (httpCode == 200) {
        String payload = http.getString();
        JsonDocument doc;
        DeserializationError error = deserializeJson(doc, payload);

        if (!error) {
            // Cập nhật Config
            JsonObject config = doc["config"];
            if (config["dataCycle"].is<int>()) sysConfig.data_cycle = config["dataCycle"];
            
            if (config["soil_min"].is<int>()) sysConfig.soil_min = config["soil_min"];
            if (config["soil_max"].is<int>()) sysConfig.soil_max = config["soil_max"];
            
            if (config["temp_min"].is<int>()) sysConfig.temp_min = config["temp_min"];
            if (config["temp_max"].is<int>()) sysConfig.temp_max = config["temp_max"];
            
            if (config["humi_min"].is<int>()) sysConfig.humi_min = config["humi_min"];
            if (config["humi_max"].is<int>()) sysConfig.humi_max = config["humi_max"];
            
            // --- QUAN TRỌNG: PULL ĐỂ ĐIỀU KHIỂN ---
            // Đọc trạng thái từ Firebase (ví dụ user bấm nút trên App) để điều khiển ESP32
            if(!sysConfig.auto_enable) {
                if (doc["status"]["relay_state"].is<int>()) {
                    int cloudRelay = doc["status"]["relay_state"];
                    bool targetState = (cloudRelay == 1);
                    
                    // Nếu khác với trạng thái hiện tại thì đổi
                    if (targetState != currentData.relay_state) {
                        Serial.printf("[Sync] Pull Command: Relay %s\n", targetState ? "ON" : "OFF");
                        controlRelay(targetState);
                    }
                }
            }
        }
    }
    http.end();
}



void firebasePushConfig() {
    if (WiFi.status() != WL_CONNECTED) return;

    HTTPClient http;
    // URL: device/{id}/config.json
    String url = String(FIREBASE_HOST) + "/devices/" + sysConfig.device_id + "/config.json?auth=" + FIREBASE_AUTH;
    
    http.begin(url);
    http.addHeader("Content-Type", "application/json");

    JsonDocument doc;
    // Đóng gói các biến cấu hình từ sysConfig vào JSON
    doc["auto_en"] = sysConfig.auto_enable;
    doc["dataCycle"] = sysConfig.data_cycle;
    
    doc["soil_min"] = sysConfig.soil_min;
    doc["soil_max"] = sysConfig.soil_max;
    
    doc["temp_min"] = sysConfig.temp_min;
    doc["temp_max"] = sysConfig.temp_max;
    
    doc["humi_min"] = sysConfig.humi_min;
    doc["humi_max"] = sysConfig.humi_max;

    String jsonStr;
    serializeJson(doc, jsonStr);

    // Dùng PATCH để cập nhật các trường này
    int httpCode = http.PATCH(jsonStr);
    
    if(httpCode > 0) {
        Serial.printf("✅ [Firebase] Config Pushed Successfully: %d\n", httpCode);
    } else {
        Serial.printf("❌ [Firebase] Push Config Failed: %s\n", http.errorToString(httpCode).c_str());
    }
    http.end();
}