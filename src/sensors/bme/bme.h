#ifndef _AQ_PC_STYLE_BME_H
#define _AQ_PC_STYLE_BME_H

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include "Adafruit_BME280.h"
#include "../../ui/ui.h"

// How often to read the BME280. Room temperature changes slowly, and a 60 s
// interval is Bosch's recommendation for weather monitoring (least self-heating).
#define BME_READ_INTERVAL_MS 60000UL

void setupBme(void);
void getTemperatureAndHumidity(void);

#endif
