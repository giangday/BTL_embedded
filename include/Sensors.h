#ifndef SENSORS_H
#define SENSORS_H
#include "Config.h"
#include <DHT.h>
void initSensors();
bool readDHT(float *t, float *h);
void controlRelay(bool state);
void toggleRelay(); // <-- PHẢI CÓ DÒNG NÀY
void autoControlLogic();

#endif