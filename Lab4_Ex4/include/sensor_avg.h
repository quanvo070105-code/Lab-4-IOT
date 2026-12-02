#ifndef __SENSOR_AVG_H__
#define __SENSOR_AVG_H__

#include <Arduino.h>

#define AVG_N 10   // moving average of the last 10 samples (20 s window)

extern SemaphoreHandle_t xSensorMutex;   // created in setup()

void addSample(float t, float h);
bool getAverage(float *t_avg, float *h_avg);
int  getSampleCount();

#endif
