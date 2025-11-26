#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#include <DHT.h>
// --- WiFi Cứng ---
#define WIFI_SSID_DEFAULT "Minhkhoa"
#define WIFI_PASS_DEFAULT "minhkhoa2022"

// --- Firebase ---
#define FIREBASE_HOST "https://esp32-a12b7-default-rtdb.firebaseio.com"
#define FIREBASE_AUTH "sOV3expxoWa9LSNLl6YrZJZXFyZkM9mRpQkuYOL2"


// Cấu hình chân (Pins)
#define DHT_PIN 15      
#define DHT_TYPE DHT11  

#define SOIL_PIN 32    
#define RELAY_PIN 2    
#define BUTTON_PIN 0   

// --- Config ---
#define DEFAULT_DEVICE_ID "esp32_01" // Đổi mặc định thành "esp32" cho khớp ví dụ
#define DEFAULT_CYCLE 2000

struct SystemConfig {
    String wifi_ssid;
    String wifi_pass;
    String device_id;
    int data_cycle;
    
    // Ngưỡng Đất
    int soil_min; int soil_max;
    // [MỚI] Ngưỡng Nhiệt độ
    int temp_min; int temp_max;
    // [MỚI] Ngưỡng Độ ẩm
    int humi_min; int humi_max;
    
    bool auto_enable;
};

struct SensorData {
    float temp;
    float hum;
    int soil;
    bool relay_state;
    bool led_state;
};

extern SystemConfig sysConfig;
extern SensorData currentData; 
extern bool needPushToFirebase;
extern SemaphoreHandle_t dataMutex; 

#endif