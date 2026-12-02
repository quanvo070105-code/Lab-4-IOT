# Lab 4 – ESP32-S3 Configuration Web Server (YoloUNO)

CO3038 – IoT Application Development (Lab) · CC06 · Group 1
Võ Minh Quân (2353022) · Nguyễn Thanh Phong (2352908) · Trần Uy Danh (2352160)

Each folder is a complete PlatformIO project (open the folder itself in VS Code).
Every exercise builds on the previous one.

| Folder | Content |
|---|---|
| `Lab4_Manual` | Lab guide Parts A–D: handout + FIX changes, LED code (B6), semaphore, tasks |
| `Lab4_Ex1` | Moving average of the last 10 samples (circular buffer + mutex) |
| `Lab4_Ex2` | Temperature level, colour and ⚠ icon decided in the browser |
| `Lab4_Ex3` | Humidity level decided on the ESP32 (`hum_level`), 1 % hysteresis |
| `Lab4_Ex4` | AP kept alive while connecting (AP+STA), settings page shows the new IP or "failed" |
| `Lab4_Ex5` | Averages, levels and alarms published to CoreIOT (MQTT) after the semaphore |

## Hardware
* LED1 = GPIO48 (on-board D13 LED), LED2 = GPIO41 (external LED + 220 Ω), BOOT = GPIO0
* DHT20 on an I²C (RED) port, SDA 11 / SCL 12

## Sensor source
`SENSOR_MODE` (in `platformio.ini`, `build_flags`): `0` DHT20 (default), `1` dummy values of
the lab guide, `2` dummy sweep 26→42 °C / 25→75 % (tests every level of Ex2, Ex3, Ex5).

## Exercise 5 – CoreIOT token
Copy `include/secrets_example.h` to `include/secrets.h` and write the device access token there.
`secrets.h` is in `.gitignore`, so the token is never uploaded.
