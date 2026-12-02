#include "global.h"
#include "mainserver.h"
#include "sensor_task.h"
#include "sensor_avg.h"

// Waits for the "Internet ready" signal
void internet_task(void *pvParameters)
{
  while (1)
  {
    // Blocked here until main_server_task calls xSemaphoreGive()
    if (xSemaphoreTake(xBinarySemaphoreInternet, portMAX_DELAY) == pdTRUE)
    {
      Serial.println("[NET] Internet ready");
      // Exercise 5: connect to CoreIOT and publish here
    }
  }
}

void setup()
{
  Serial.begin(115200);

  // 1) Create the semaphore BEFORE any task uses it
  xBinarySemaphoreInternet = xSemaphoreCreateBinary();
  xSensorMutex = xSemaphoreCreateMutex();   // Ex1: protects the average buffer

  // 2) Start the tasks
  xTaskCreate(main_server_task, "server", 8192, NULL, 2, NULL);
  xTaskCreate(internet_task, "internet", 4096, NULL, 1, NULL);
  xTaskCreate(sensor_task, "sensor", 4096, NULL, 1, NULL);
}

void loop() { vTaskDelay(pdMS_TO_TICKS(1000)); }   // nothing to do
