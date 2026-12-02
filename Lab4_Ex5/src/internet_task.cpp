#include <WiFi.h>
#include <PubSubClient.h>
#include "global.h"
#include "sensor_avg.h"
#include "levels.h"
#include "internet_task.h"

// ---- CoreIOT (ThingsBoard MQTT API) ----
#if __has_include("secrets.h")
#include "secrets.h"            // real token, not uploaded to GitHub
#endif
#ifndef COREIOT_TOKEN
#define COREIOT_TOKEN "***"     // placeholder: put the token in include/secrets.h
#endif
#define COREIOT_HOST "app.coreiot.io"
#define COREIOT_PORT 1883
#define TOPIC_TELEMETRY "v1/devices/me/telemetry"

#define PUBLISH_PERIOD_MS 10000   // averaged telemetry every 10 s
#define CHECK_PERIOD_MS    1000   // alarm check every 1 s
#define BACKOFF_MIN_MS     2000   // broker reconnect: 2 s, 4 s, 8 s ... 60 s
#define BACKOFF_MAX_MS    60000

// An alarm is reported once per Danger event: "active" is the current
// condition, "reported" is what CoreIOT was last told. A message is sent
// only when they differ, so nothing is repeated every 10 s and an alarm
// that starts while offline is sent after the next connection.
struct Alarm
{
  const char *key;        // telemetry key, e.g. "temp_alarm"
  bool active;
  bool reported;
};
static Alarm tempAlarm = {"temp_alarm", false, false};
static Alarm humAlarm  = {"hum_alarm",  false, false};

static bool mqttConnect(PubSubClient &mqtt)
{
  String clientId = "LAB4-" + WiFi.macAddress();
  Serial.printf("[MQTT] connecting to %s ... ", COREIOT_HOST);
  // ThingsBoard API: the access token is the MQTT user name
  if (mqtt.connect(clientId.c_str(), COREIOT_TOKEN, NULL))
  {
    Serial.println("ok");
    return true;
  }
  Serial.printf("failed, rc=%d\n", mqtt.state());
  return false;
}

static void publishTelemetry(PubSubClient &mqtt)
{
  float t, h;
  if (!getAverage(&t, &h))
    return;                                   // no sample yet
  char buf[192];
  snprintf(buf, sizeof(buf),
           "{\"temperature\":%.2f,\"humidity\":%.2f,"
           "\"temp_level\":\"%s\",\"hum_level\":\"%s\"}",
           t, h, tempLevel(t), getHumLevel());
  bool ok = mqtt.publish(TOPIC_TELEMETRY, buf);
  Serial.printf("[MQTT] %s %s\n", ok ? "sent" : "FAILED", buf);
}

// Update the alarm conditions from the averaged values
static void updateAlarms()
{
  float t, h;
  if (!getAverage(&t, &h))
    return;
  // Temperature: enter at 40 C, leave below 39.5 C (hysteresis)
  if (!tempAlarm.active && t >= T_DANGER)
    tempAlarm.active = true;
  else if (tempAlarm.active && t < T_DANGER - T_HYST)
    tempAlarm.active = false;
  // Humidity: the level already has hysteresis (Ex3)
  humAlarm.active = (strcmp(getHumLevel(), "danger") == 0);
}

// Send the alarm change (start or end) if CoreIOT does not know it yet
static void reportAlarm(PubSubClient &mqtt, Alarm &a, float value)
{
  if (a.active == a.reported)
    return;
  char buf[128];
  snprintf(buf, sizeof(buf), "{\"%s\":%s,\"alarm_value\":%.2f}",
           a.key, a.active ? "true" : "false", value);
  if (mqtt.publish(TOPIC_TELEMETRY, buf))
  {
    a.reported = a.active;
    Serial.printf("[ALARM] %s %s (%.2f)\n", a.key,
                  a.active ? "STARTED" : "cleared", value);
  }
}

void internet_task(void *pvParameters)
{
  WiFiClient net;
  PubSubClient mqtt(net);      // owned only by this task
  mqtt.setServer(COREIOT_HOST, COREIOT_PORT);
  mqtt.setKeepAlive(30);
  mqtt.setSocketTimeout(5);    // a lost broker never blocks for long

  while (1)
  {
    // Sleep (0 % CPU) until main_server_task reports WL_CONNECTED
    xSemaphoreTake(xBinarySemaphoreInternet, portMAX_DELAY);
    Serial.println("[NET] Internet ready");
    if (strcmp(COREIOT_TOKEN, "***") == 0)
      Serial.println("[MQTT] WARNING: no token - create include/secrets.h");

    unsigned long backoff = BACKOFF_MIN_MS;
    unsigned long lastTry = millis() - backoff;   // try at once
    unsigned long lastPub = millis() - PUBLISH_PERIOD_MS;
    unsigned long lastCheck = 0;

    // Work while the board is in station mode; BOOT clears isWifiConnected
    while (isWifiConnected)
    {
      if (millis() - lastCheck >= CHECK_PERIOD_MS)
      {
        lastCheck = millis();
        updateAlarms();
      }

      if (!mqtt.connected())
      {
        // Broker lost or not reached yet: retry with exponential back-off
        if (WiFi.status() == WL_CONNECTED && millis() - lastTry >= backoff)
        {
          lastTry = millis();
          if (mqttConnect(mqtt))
          {
            backoff = BACKOFF_MIN_MS;
            lastPub = millis() - PUBLISH_PERIOD_MS;   // publish at once
          }
          else
          {
            backoff = min(backoff * 2, (unsigned long)BACKOFF_MAX_MS);
            Serial.printf("[MQTT] next try in %lu s\n", backoff / 1000);
          }
        }
      }
      else
      {
        mqtt.loop();
        float t, h;
        if (getAverage(&t, &h))
        {
          reportAlarm(mqtt, tempAlarm, t);
          reportAlarm(mqtt, humAlarm, h);
        }
        if (millis() - lastPub >= PUBLISH_PERIOD_MS)
        {
          lastPub = millis();
          publishTelemetry(mqtt);
        }
      }
      vTaskDelay(pdMS_TO_TICKS(100));
    }

    // BOOT -> AP mode: stop cleanly and wait for the next connection
    if (mqtt.connected())
      mqtt.disconnect();
    net.stop();
    Serial.println("[NET] Wi-Fi gone (AP mode): MQTT stopped, waiting");
  }
}
