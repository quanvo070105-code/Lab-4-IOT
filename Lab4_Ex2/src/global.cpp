#include "global.h"

float glob_temperature = 0;
float glob_humidity = 0;

String ssid = "ESP32-TEAM01";   // AP name: unique per team (Group 1)
String password = "12345678";   // >= 8 characters

String wifi_ssid = "";          // set by /connect
String wifi_password = "";

bool isWifiConnected = false;
SemaphoreHandle_t xBinarySemaphoreInternet = NULL;   // created in setup()
