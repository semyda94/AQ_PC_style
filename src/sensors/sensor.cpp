#include "sensors.h"
#include "aht/ahtAdafruit.h"
#include "bme/bme.h"
#include "ens/ens.h"
// #include "scd/scd.h"

///////////////////// FUNCTIONS DECLARATION ////////////////////

// void setupEns(void);
// void sensorMeasurements(void* pvParameters);

///////////////////// FUNCTIONS IMPLEMENTATION ////////////////////

void setupSensors(void) 
{
  Serial1.println("========== BEGIN SENSORS SETUP ==========");
    
  setupEns();
  setupBme();

  // setupScd();

  // setupAht();

  Serial1.println("========== END SENSORS SETUP ==========");
}

void sensorMeasurements(void* pvParameters)
{
  bool firstBmeRead = true;
  unsigned long lastBmeRead = 0;

  while (1) {
    Serial1.println("========== BEGIN SENSORS MEASUREMENTS ==========");

    getAqiCo2();

    // BME280 is read less often than the loop runs, to keep it from self-heating
    if (firstBmeRead || millis() - lastBmeRead >= BME_READ_INTERVAL_MS) {
      getTemperatureAndHumidity();
      lastBmeRead = millis();
      firstBmeRead = false;
    }

    // getAqi();

    Serial1.println("========== END SENSORS MEASUREMENTS ==========");
    delay(5000);
  }
}
