#include "bme.h"

///////////////////// VARIABLES DECLARATION ////////////////////
Adafruit_BME280 bme;
// Adafruit_Sensor *aht_humidity, *aht_temp;

///////////////////// FUNCTIONS DECLARATION ////////////////////

void setupAht(void);

///////////////////// FUNCTIONS IMPLEMENTATION ////////////////////

void setupBme(void)
{
  Serial1.println("========== BEGIN BME SENSOR (Temp and Hum) SETUP ==========");
    unsigned status;
    
    status = bme.begin(0x76);

    if (!status) {
        Serial1.println("Could not find a valid BME280 sensor, check wiring, address, sensor ID!");
        Serial1.print("SensorID was: 0x"); Serial1.println(bme.sensorID(),16);
        Serial1.print("        ID of 0xFF probably means a bad address, a BMP 180 or BMP 085\n");
        Serial1.print("   ID of 0x56-0x58 represents a BMP 280,\n");
        Serial1.print("        ID of 0x60 represents a BME 280.\n");
        Serial1.print("        ID of 0x61 represents a BME 680.\n");
    } else {
        Serial1.print("BME280 found at 0x76, sensor ID: 0x"); Serial1.println(bme.sensorID(), 16);

        // Forced mode: the sensor takes one measurement only when asked
        // (takeForcedMeasurement), then goes back to sleep. The library default
        // (normal mode, 16x oversampling) measures non-stop and self-heats the
        // sensor, so temperature reads high. 1x oversampling with the filter off
        // is Bosch's recommended "weather monitoring" setup.
        // Pressure is skipped (not used in the project): it is the highest-current
        // phase and skipping it cuts each measurement from ~9.3 ms to ~6.4 ms.
        // Note: readPressure() returns NAN while pressure sampling is off.
        // Standby time is not set: it only applies in normal mode.
        bme.setSampling(Adafruit_BME280::MODE_FORCED,
                        Adafruit_BME280::SAMPLING_X1,     // temperature
                        Adafruit_BME280::SAMPLING_NONE,   // pressure (off)
                        Adafruit_BME280::SAMPLING_X1,     // humidity
                        Adafruit_BME280::FILTER_OFF);

        // A test measurement confirms forced mode works end to end
        if (bme.takeForcedMeasurement()) {
            Serial1.println("BME280 setup done: forced mode, temp/hum 1x oversampling, pressure off, filter off");
            Serial1.printf("BME280 test reading: %.1f C, %.1f %% rH\n",
                           bme.readTemperature(), bme.readHumidity());
        } else {
            Serial1.println("BME280 found, but test measurement in forced mode failed!");
        }
    }

  Serial1.println("========== END BME SENSOR (Temp and Hum) SETUP ==========");
}

void getTemperatureAndHumidity(void)
{
  // Trigger one measurement and block until it completes (~6.4 ms max with current settings).
  // Returns false if setup failed (sensor not in forced mode) or the sensor
  // doesn't finish within 2 s; keep the last values on screen in that case.
  if (!bme.takeForcedMeasurement()) {
    Serial1.println("BME280 measurement failed, skipping update");
    return;
  }

  float temp = bme.readTemperature();
  float hum = bme.readHumidity();

  if (isnan(temp) || isnan(hum)) {
    Serial1.println("BME280 returned invalid data, skipping update");
    return;
  }

  /* Log the results (humidity is measured in % relative humidity (% rH) */
  Serial1.print("\t\tHumidity: ");
  Serial1.print(hum);
  Serial1.println(" % rH");
  Serial1.print("\t\tTemperature: ");
  Serial1.print(temp);
  Serial1.println(" degrees C");


  //display on screen
  char tempBuff[20];
  snprintf (tempBuff, sizeof(tempBuff), "%.1f C", temp);
  lv_label_set_text(ui_HomeScreenTempLabel, tempBuff );
  lv_arc_set_value(ui_TemperatureArc, temp * 100);

  char humBuff[20];
  snprintf (humBuff, sizeof(humBuff), "%.1f %%", hum);
  lv_label_set_text(ui_HomeScreenHumLabel, humBuff );
  lv_arc_set_value(ui_HumidityArc, hum * 100 );

}