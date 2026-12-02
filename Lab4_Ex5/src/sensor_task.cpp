#include "sensor_task.h"
#include "global.h"
#include "sensor_avg.h"
#include "levels.h"

#if SENSOR_MODE == SENSOR_DHT20
#include <Wire.h>
#include "DHT20.h"
static DHT20 dht20;
#endif

// Initialise the selected sensor source
static void sensor_init()
{
#if SENSOR_MODE == SENSOR_DHT20
  Wire.begin(11, 12);                 // I2C on the RED ports of the YoloUNO
  if (!dht20.begin())
    Serial.println("[SENSOR] DHT20 not found - check the I2C cable");
  vTaskDelay(pdMS_TO_TICKS(1000));    // DHT20 allows one read() per second
#elif SENSOR_MODE == SENSOR_DUMMY
  Serial.println("[SENSOR] dummy values (lab guide)");
#else
  Serial.println("[SENSOR] dummy sweep through all levels");
#endif
}

// Take one sample. Returns false when the sensor gave no valid value.
static bool read_sensor(float *t, float *h)
{
#if SENSOR_MODE == SENSOR_DHT20
  int status = dht20.read();
  if (status != DHT20_OK)
  {
    Serial.printf("[SENSOR] DHT20 read error %d\n", status);
    return false;
  }
  *t = dht20.getTemperature();
  *h = dht20.getHumidity();
  return true;
#elif SENSOR_MODE == SENSOR_DUMMY
  *t = 28.0 + random(0, 300) / 100.0;   // 28.00 .. 30.99
  *h = 60.0 + random(0, 500) / 100.0;   // 60.00 .. 64.99
  return true;
#else
  // Triangle wave: 0 -> 1 -> 0 in 120 samples (4 min), plus a little noise.
  // Temperature 26 .. 42 C and humidity 25 .. 75 % cross every threshold.
  static uint32_t k = 0;
  float p = (k++ % 120) / 120.0f;
  float tri = (p < 0.5f) ? 2.0f * p : 2.0f - 2.0f * p;
  *t = 26.0f + 16.0f * tri + random(-30, 31) / 100.0f;
  *h = 25.0f + 50.0f * tri + random(-100, 101) / 100.0f;
  return true;
#endif
}

// Sensor task: one sample every 2 s into the moving-average buffer (Ex1)
// and update of the humidity level with hysteresis (Ex3)
void sensor_task(void *pvParameters)
{
  sensor_init();
  while (1)
  {
    float t, h;
    if (read_sensor(&t, &h))      // a failed read adds nothing to the buffer
    {
      glob_temperature = t;       // latest raw value (kept for comparison)
      glob_humidity = h;
      addSample(t, h);

      float t_avg, h_avg;
      getAverage(&t_avg, &h_avg);
      Serial.printf("[SENSOR] raw T=%.2f H=%.2f | avg(%d) T=%.2f H=%.2f\n",
                    t, h, getSampleCount(), t_avg, h_avg);

      updateHumLevel(h_avg);      // prints [HUM] only when the level changes
    }
    vTaskDelay(pdMS_TO_TICKS(SENSOR_PERIOD_MS));
  }
}
