#include "levels.h"

// One copy of each name, so levels can be compared by pointer
static const char LV_DRY[]    = "dry";
static const char LV_OK[]     = "ok";
static const char LV_HUMID[]  = "humid";
static const char LV_DANGER[] = "danger";
static const char LV_NONE[]   = "none";

// Written only by the sensor task; a pointer is read/written in one access
static const char *volatile hum_level_cur = LV_NONE;

const char *tempLevel(float t)
{
  if (t >= T_DANGER)  return "danger";
  if (t >= T_WARNING) return "warning";
  if (t >= T_CAUTION) return "caution";
  return "normal";
}

const char *humLevel(float h)
{
  if (h < H_DRY)    return LV_DRY;
  if (h < H_HUMID)  return LV_OK;
  if (h < H_DANGER) return LV_HUMID;
  return LV_DANGER;
}

// Order of the levels along the humidity axis
static int humRank(const char *lv)
{
  if (lv == LV_DRY)   return 0;
  if (lv == LV_OK)    return 1;
  if (lv == LV_HUMID) return 2;
  return 3;           // LV_DANGER
}

const char *updateHumLevel(float h)
{
  const char *cur = hum_level_cur;
  const char *next = humLevel(h);

  if (cur != LV_NONE && next != cur)
  {
    int rc = humRank(cur), rn = humRank(next);
    // Leaving humid/danger downwards: h must be 1 % below the threshold
    // (e.g. leave humid only below 59 %)
    if (rc >= 2 && rn < rc)
      next = humLevel(h + H_HYST);
    // Leaving dry upwards: h must be 1 % above the threshold (31 %)
    else if (rc == 0 && rn > rc)
      next = humLevel(h - H_HYST);
  }

  if (next != cur)
  {
    Serial.printf("[HUM] level %s -> %s (%.1f %%)\n", cur, next, h);
    hum_level_cur = next;
  }
  return next;
}

const char *getHumLevel()
{
  return hum_level_cur;
}
