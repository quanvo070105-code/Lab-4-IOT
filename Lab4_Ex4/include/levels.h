#ifndef __LEVELS_H__
#define __LEVELS_H__

#include <Arduino.h>

// Humidity thresholds (%RH) - Exercise 3
#define H_DRY    30.0f   // below: dry (ESD risk)
#define H_HUMID  60.0f   // from here: humid
#define H_DANGER 70.0f   // from here: danger (condensation, corrosion)
#define H_HYST    1.0f   // hysteresis when going back towards "ok"

// Level of a humidity value, without hysteresis: "ok", "dry", "humid", "danger"
const char *humLevel(float h);

// Level with hysteresis, updated by the sensor task after each sample.
// Prints one line on Serial when the level changes.
const char *updateHumLevel(float h);

// Current level for the web server ("none" before the first sample)
const char *getHumLevel();

#endif
