#include "Storage.h"
#include <Preferences.h>

Preferences preferences;
SystemConfig sysConfig;
SemaphoreHandle_t dataMutex = NULL;

void initStorage() {
    preferences.begin("iot_config", false);
    dataMutex = xSemaphoreCreateMutex();
}

void loadConfig() {
    sysConfig.wifi_ssid = preferences.getString("ssid", WIFI_SSID_DEFAULT);
    sysConfig.wifi_pass = preferences.getString("pass", WIFI_PASS_DEFAULT);
    sysConfig.device_id = preferences.getString("dev_id", DEFAULT_DEVICE_ID);
    
    sysConfig.data_cycle = preferences.getInt("cycle", DEFAULT_CYCLE);
    sysConfig.auto_enable = preferences.getBool("auto", false);

    // Load ngưỡng
    sysConfig.soil_min = preferences.getInt("soil_min", 40);
    sysConfig.soil_max = preferences.getInt("soil_max", 60);
    
    sysConfig.temp_min = preferences.getInt("temp_min", 20);
    sysConfig.temp_max = preferences.getInt("temp_max", 35);
    
    sysConfig.humi_min = preferences.getInt("humi_min", 50);
    sysConfig.humi_max = preferences.getInt("humi_max", 80);
}

void saveConfig() {
    preferences.putString("ssid", sysConfig.wifi_ssid);
    preferences.putString("pass", sysConfig.wifi_pass);
    preferences.putString("dev_id", sysConfig.device_id);
    
    preferences.putInt("cycle", sysConfig.data_cycle);
    preferences.putBool("auto", sysConfig.auto_enable);
    
    preferences.putInt("soil_min", sysConfig.soil_min);
    preferences.putInt("soil_max", sysConfig.soil_max);
    
    preferences.putInt("temp_min", sysConfig.temp_min);
    preferences.putInt("temp_max", sysConfig.temp_max);
    
    preferences.putInt("humi_min", sysConfig.humi_min);
    preferences.putInt("humi_max", sysConfig.humi_max);
}