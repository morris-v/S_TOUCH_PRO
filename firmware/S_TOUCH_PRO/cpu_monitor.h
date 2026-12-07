#ifndef CPU_MONITOR_H
#define CPU_MONITOR_H

#include <Arduino.h>

#if defined(CONFIG_IDF_TARGET_ESP32C3)
  #define C3_MONO_LED_PIN 8
#else
  #ifndef RGB_LED_PIN
    #if defined(RGB_BUILTIN)
      #define RGB_LED_PIN RGB_BUILTIN
    #else
      #define RGB_LED_PIN 48
    #endif
  #endif
#endif

#define RGB_BRIGHTNESS 40

enum WifiVisualState {
  WIFI_VISUAL_CONNECTED = 0,
  WIFI_VISUAL_CONNECTING,
  WIFI_VISUAL_DISCONNECTED
};

volatile WifiVisualState wifiVisualState = WIFI_VISUAL_CONNECTING;

volatile unsigned long lastWebActivityTime = 0;
volatile bool forceHighLoadIndicator = false;
unsigned long heavyLoadStartTime = 0;

uint8_t curR = 255, curG = 255, curB = 255;
void setRgbColor(uint8_t r, uint8_t g, uint8_t b) {
#if defined(CONFIG_IDF_TARGET_ESP32C3)
  static bool pinConfigured = false;
  if (!pinConfigured) {
    pinMode(C3_MONO_LED_PIN, OUTPUT);
    pinConfigured = true;
  }

  bool activo = (r > 0 || g > 0 || b > 0);
  digitalWrite(C3_MONO_LED_PIN, activo ? LOW : HIGH);
#else
  #ifdef RGB_LED_PIN
    if (r != curR || g != curG || b != curB) {
      curR = r; curG = g; curB = b;
      neopixelWrite(RGB_LED_PIN, r, g, b);
    }
  #endif
#endif
}

void registrarActividadWeb() {
  lastWebActivityTime = millis();
}

#include <esp_freertos_hooks.h>

static volatile uint32_t idleCount0 = 0;
#if !defined(CONFIG_IDF_TARGET_ESP32C3)
static volatile uint32_t idleCount1 = 0;
#endif
static uint32_t maxIdlePerSec = 1;
static uint32_t lastIdleSample0 = 0;
#if !defined(CONFIG_IDF_TARGET_ESP32C3)
static uint32_t lastIdleSample1 = 0;
#endif
static unsigned long lastCheckTime = 0;
static uint8_t cpuUsagePct = 3;

static bool IRAM_ATTR idleHook0() {
  idleCount0++;
  return true;
}

#if !defined(CONFIG_IDF_TARGET_ESP32C3)
static bool IRAM_ATTR idleHook1() {
  idleCount1++;
  return true;
}
#endif

void initIdleHooks() {
  esp_register_freertos_idle_hook_for_cpu(idleHook0, 0);
#if !defined(CONFIG_IDF_TARGET_ESP32C3)
  esp_register_freertos_idle_hook_for_cpu(idleHook1, 1);
#endif
}

uint8_t getCpuUsagePercent() {
  unsigned long now = millis();
  unsigned long dt = now - lastCheckTime;
  if (dt >= 800) {
    uint32_t c0 = idleCount0;
    uint32_t d0 = c0 - lastIdleSample0;
    lastIdleSample0 = c0;

#if !defined(CONFIG_IDF_TARGET_ESP32C3)
    uint32_t c1 = idleCount1;
    uint32_t d1 = c1 - lastIdleSample1;
    lastIdleSample1 = c1;
    uint32_t totalIdle = (d0 + d1) / 2;
#else
    uint32_t totalIdle = d0;
#endif

    uint32_t normalizedIdle = (uint64_t)totalIdle * 1000 / dt;
    if (normalizedIdle > maxIdlePerSec) {
      maxIdlePerSec = normalizedIdle;
    }

    if (maxIdlePerSec > 0) {
      uint32_t idlePct = (normalizedIdle * 100) / maxIdlePerSec;
      if (idlePct > 100) idlePct = 100;
      cpuUsagePct = 100 - idlePct;
      if (cpuUsagePct < 2) cpuUsagePct = 2;
    }
    lastCheckTime = now;
  }
  return cpuUsagePct;
}

extern bool modoPortal;

void taskCpuMonitor(void *pvParameters) {

  vTaskDelay(pdMS_TO_TICKS(1500));

  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(40));

    unsigned long ahora = millis();

    if (modoPortal) {
#if defined(CONFIG_IDF_TARGET_ESP32C3)

      unsigned long t = ahora % 4400;
      bool on = (t < 720) ? ((t % 240) < 120) :
                (t >= 1000 && t < 2440) ? (((t - 1000) % 480) < 360) :
                (t >= 2720 && t < 3440) ? (((t - 2720) % 240) < 120) : false;
      setRgbColor(on ? 40 : 0, on ? 40 : 0, on ? 40 : 0);
#else

      unsigned long t = ahora % 1300;
      uint8_t br = 0;
      if (t < 180) {
        br = (t < 90) ? (t * 30 / 90) : ((180 - t) * 30 / 90);
      } else if (t < 280) {
        br = 5;
      } else if (t < 520) {
        uint8_t dt = t - 280;
        br = (dt < 120) ? (5 + dt * 40 / 120) : (45 - (dt - 120) * 45 / 120);
      } else {
        br = 0;
      }
      setRgbColor(0, (uint8_t)(br * 0.75), br);
#endif
      continue;
    }

    if (wifiVisualState != WIFI_VISUAL_CONNECTED) {
#if defined(CONFIG_IDF_TARGET_ESP32C3)

      unsigned long t = ahora % 240;
      bool on = (t < 120);
      setRgbColor(on ? 40 : 0, 0, 0);
#else

      if (wifiVisualState == WIFI_VISUAL_CONNECTING) {

        unsigned long t = ahora % 400;
        bool on = (t < 200);
        if (on) {
          setRgbColor(RGB_BRIGHTNESS, 0, RGB_BRIGHTNESS);
        } else {
          setRgbColor(0, 0, 0);
        }
      } else {

        setRgbColor(RGB_BRIGHTNESS, 0, RGB_BRIGHTNESS);
      }
#endif
      continue;
    }

    if (forceHighLoadIndicator) {
      if (heavyLoadStartTime == 0) heavyLoadStartTime = ahora;
      if (ahora - heavyLoadStartTime > 10000) {
        forceHighLoadIndicator = false;
        heavyLoadStartTime = 0;
      }
    } else {
      heavyLoadStartTime = 0;
    }

    if (forceHighLoadIndicator) {
      setRgbColor(RGB_BRIGHTNESS, 0, 0);
    } else if (ahora - lastWebActivityTime < 120) {
      setRgbColor(RGB_BRIGHTNESS, (uint8_t)(RGB_BRIGHTNESS * 0.7), 0);
    } else {
      setRgbColor(0, RGB_BRIGHTNESS, 0);
    }
  }
}

void initCpuMonitor() {

  setRgbColor(0, RGB_BRIGHTNESS, 0);

  initIdleHooks();

#if defined(CONFIG_IDF_TARGET_ESP32C3)
  xTaskCreatePinnedToCore(
    taskCpuMonitor,
    "CpuMonitor",
    3072,
    NULL,
    0,
    NULL,
    0
  );
#else
  xTaskCreatePinnedToCore(
    taskCpuMonitor,
    "CpuMonitor",
    3072,
    NULL,
    0,
    NULL,
    1
  );
#endif
}

#endif
