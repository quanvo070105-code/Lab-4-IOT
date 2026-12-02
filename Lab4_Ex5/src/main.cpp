#include "global.h"
#include "mainserver.h"
#include "sensor_task.h"
#include "sensor_avg.h"
#include "internet_task.h"

void setup()
{
  Serial.begin(115200);

  // 1) Create the semaphore BEFORE any task uses it
  xBinarySemaphoreInternet = xSemaphoreCreateBinary();
  xSensorMutex = xSemaphoreCreateMutex();   // Ex1: protects the average buffer

  // 2) Start the tasks
  xTaskCreate(main_server_task, "server", 8192, NULL, 2, NULL);
  xTaskCreate(internet_task, "internet", 8192, NULL, 1, NULL);
  xTaskCreate(sensor_task, "sensor", 4096, NULL, 1, NULL);
}

void loop() { vTaskDelay(pdMS_TO_TICKS(1000)); }   // nothing to do
