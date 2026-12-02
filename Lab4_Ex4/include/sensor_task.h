#ifndef __SENSOR_TASK_H__
#define __SENSOR_TASK_H__

#include <Arduino.h>

// Where the temperature / humidity values come from
#define SENSOR_DHT20 0   // real DHT20 on the I2C (RED) port, SDA 11 / SCL 12
#define SENSOR_DUMMY 1   // dummy task of the lab guide (28..31 C, 60..65 %)
#define SENSOR_SWEEP 2   // dummy values that sweep slowly through every level

#ifndef SENSOR_MODE
#define SENSOR_MODE SENSOR_DHT20
#endif

#define SENSOR_PERIOD_MS 2000   // one sample every 2 s

void sensor_task(void *pvParameters);

#endif
