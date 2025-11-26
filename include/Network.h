#ifndef NETWORK_H
#define NETWORK_H
#include "Config.h"

void initNetwork();
void handleNetworkLoop(); // Gọi trong loop
bool isApMode();


void handleToggle();
void handleRoot();
void handleData();
void handleSave();
void handleScan();
#endif