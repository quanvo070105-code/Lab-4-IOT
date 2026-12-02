#ifndef __INTERNET_TASK_H__
#define __INTERNET_TASK_H__

#include <Arduino.h>

// Ex5: waits for "Internet ready", then publishes to CoreIOT until BOOT
void internet_task(void *pvParameters);

#endif
