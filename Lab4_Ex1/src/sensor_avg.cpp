#include "sensor_avg.h"

// Circular buffers: written by the sensor task, read by the server task
static float temp_buf[AVG_N], hum_buf[AVG_N];
static int buf_idx = 0, buf_count = 0;

SemaphoreHandle_t xSensorMutex = NULL;   // created in setup()

void addSample(float t, float h)
{
  xSemaphoreTake(xSensorMutex, portMAX_DELAY);
  temp_buf[buf_idx] = t;
  hum_buf[buf_idx] = h;
  buf_idx = (buf_idx + 1) % AVG_N;       // wrap-around
  if (buf_count < AVG_N)
    buf_count++;                         // grows up to AVG_N, then stays
  xSemaphoreGive(xSensorMutex);
}

bool getAverage(float *t_avg, float *h_avg)
{
  xSemaphoreTake(xSensorMutex, portMAX_DELAY);
  int n = buf_count;
  float t_sum = 0, h_sum = 0;
  // Before the buffer is full only the first buf_count slots hold samples
  for (int i = 0; i < n; i++)
  {
    t_sum += temp_buf[i];
    h_sum += hum_buf[i];
  }
  xSemaphoreGive(xSensorMutex);

  if (n == 0)        // no sample yet: no division by zero
    return false;
  *t_avg = t_sum / n;
  *h_avg = h_sum / n;
  return true;
}

int getSampleCount()
{
  xSemaphoreTake(xSensorMutex, portMAX_DELAY);
  int n = buf_count;
  xSemaphoreGive(xSensorMutex);
  return n;
}
