/*
 * ==============================================================================
 *  S_TOUCH_PRO — local server firmware for SoundTouch® speakers
 *  Target boards: ESP32-S3 (DevKit / SuperMini) and ESP32-C3 SuperMini
 *  Version: see version.h (STPRO_VERSION)
 *
 *  S_TOUCH_PRO is an independent, non-commercial project. Bose does not in any
 *  way endorse, approve of, or sponsor it. See EULA.md.
 *  Bose and SoundTouch are trademarks of Bose Corporation.
 *
 *  Developer: morris-v — https://github.com/morris-v
 * ==============================================================================
 */

#include "version.h"
#include "cpu_monitor.h"
#include "memoria.h"
#include "portal.h"
#include "app.h"

// true while the first-time Wi-Fi setup portal is running (no home network yet)
bool modoPortal = false;

// Status LED and factory-reset button
#if defined(CONFIG_IDF_TARGET_ESP32C3)
// On the C3 SuperMini GPIO 8 belongs to the CPU-load LED (cpu_monitor.h).
const int ledPin = -1;
#else
const int ledPin = 8;
#endif
const int btnResetPin = 5;   // hold LOW for 3 s = erase all settings

inline void setStatusLed(uint8_t val) {
  if (ledPin >= 0) digitalWrite(ledPin, val);
}

unsigned long lastBlinkMs = 0;
bool ledOn = false;

unsigned long buttonDownMs = 0;
bool buttonHeld = false;

void printSystemTelemetry() {
  unsigned long sec = millis() / 1000;
  unsigned long hrs = sec / 3600;
  unsigned long min = (sec % 3600) / 60;
  unsigned long s = sec % 60;

  Serial.println("\n================ ESP32 HEALTH REPORT ================");
  Serial.printf(" Uptime      : %luh %lum %lus | CPU: %d MHz\n", hrs, min, s, ESP.getCpuFreqMHz());
  Serial.printf(" Temperature : %.1f C\n", temperatureRead());
  Serial.printf(" Free RAM    : %d KB | Largest block: %d KB | Minimum: %d KB\n",
                ESP.getFreeHeap() / 1024, ESP.getMaxAllocHeap() / 1024, ESP.getMinFreeHeap() / 1024);

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println(" Wi-Fi       : DISCONNECTED (reconnect supervisor running)");
    Serial.println("=====================================================\n");
    return;
  }

  int rssi = WiFi.RSSI();
  const char* quality = (rssi > -60) ? "Excellent" : ((rssi > -75) ? "Good" : "Weak");
  extern GabboListener gabboListener;

  Serial.printf(" Wi-Fi       : \"%s\" (ch %d) | RSSI: %d dBm (%s)\n",
                WiFi.SSID().c_str(), WiFi.channel(), rssi, quality);
  Serial.printf(" Local IP    : %s | mDNS: %s.local\n", WiFi.localIP().toString().c_str(), mdns_name.c_str());
  Serial.printf(" Speakers    : %d with an open notification socket\n", gabboListener.getSpeakerCount());
  Serial.println("=====================================================\n");
}

// -----------------------------------------------------------------------------
// Wi-Fi reconnect supervisor
// -----------------------------------------------------------------------------
bool wifiWasConnected = true;
unsigned long wifiLostMs = 0;
unsigned long lastWifiRetryMs = 0;
int wifiRetryCount = 0;

void wifiSupervisor() {
  if (modoPortal) return;
  if (wifi_ssid.length() == 0) return;

  wl_status_t st = WiFi.status();

  if (st != WL_CONNECTED) {
    unsigned long now = millis();

    if (wifiWasConnected) {
      wifiWasConnected = false;
      wifiLostMs = now;
      lastWifiRetryMs = now;
      wifiRetryCount = 0;
      wifiVisualState = WIFI_VISUAL_CONNECTING;
      setStatusLed(HIGH);
      Serial.println("\n[WIFI] Link to the router lost");
      Serial.printf("[WIFI] Reconnecting to '%s'...\n", wifi_ssid.c_str());
    }

    // Fail-safe: reboot after 5 min without Wi-Fi (15 min when "network watch" is on,
    // because a home modem can take ~5 min to come back).
    extern bool isNetPoliceEnabled();
    bool netWatch = isNetPoliceEnabled();
    unsigned long maxOutage = netWatch ? 900000UL : 300000UL;
    if ((long)(now - (wifiLostMs + maxOutage)) >= 0) {
      Serial.println("\n[WIFI] Outage limit reached: clean reboot of the ESP32...");
      delay(500);
      ESP.restart();
    }

    // First 4 s after a retry = "connecting" LED pattern, then "disconnected".
    if ((long)(now - (lastWifiRetryMs + 4000)) >= 0) {
      wifiVisualState = WIFI_VISUAL_DISCONNECTED;
    } else {
      wifiVisualState = WIFI_VISUAL_CONNECTING;
    }

    // Retry every 10 s (network watch on: 10, 20, 40 s, then every 60 s).
    unsigned long retryWait = 10000UL;
    if (netWatch) { retryWait = 10000UL << (wifiRetryCount < 3 ? wifiRetryCount : 3); if (retryWait > 60000UL) retryWait = 60000UL; }
    if ((long)(now - (lastWifiRetryMs + retryWait)) >= 0) {
      lastWifiRetryMs = now;
      wifiRetryCount++;
      wifiVisualState = WIFI_VISUAL_CONNECTING;
      Serial.printf("[WIFI] Retry #%d to '%s' (down for %lu s)\n",
                    wifiRetryCount, wifi_ssid.c_str(), (now - wifiLostMs) / 1000);

      WiFi.disconnect(false);
      delay(60);
      WiFi.setHostname("STPro");
      WiFi.STA.setHostname("STPro");
      WiFi.enableIPv6();
      WiFi.setScanMethod(WIFI_ALL_CHANNEL_SCAN);
      WiFi.setSortMethod(WIFI_CONNECT_AP_BY_SIGNAL);
      WiFi.begin(wifi_ssid.c_str(), wifi_pass.c_str());
    }
  } else if (!wifiWasConnected) {
    wifiWasConnected = true;
    wifiVisualState = WIFI_VISUAL_CONNECTED;
    unsigned long outageSec = (millis() - wifiLostMs) / 1000;

    Serial.printf("[WIFI] Reconnected: IP %s | ch %d | RSSI %d dBm | after %lu s and %d retries\n",
                  WiFi.localIP().toString().c_str(), WiFi.channel(), WiFi.RSSI(), outageSec, wifiRetryCount);

    MDNS.end();
    if (MDNS.begin(mdns_name.c_str())) {
      Serial.println("[MDNS] http://" + mdns_name + ".local is back");
    }

    applyTimeZone();

    extern bool isNetPoliceEnabled();
    if (isNetPoliceEnabled()) {
      // Network watch waits until the network is stable, then checks the IP and the speakers.
      extern void netPoliceOnWifiBack(unsigned long cutSec);
      netPoliceOnWifiBack(outageSec);
    } else {
      extern void checkEspIpGuardian(const String& currentEspIp);
      checkEspIpGuardian(WiFi.localIP().toString());

      extern void rsOnNetworkEvent(const String& why);
      rsOnNetworkEvent("STPro Wi-Fi reconnected after " + String(outageSec) + " s");
    }

    wifiRetryCount = 0;
    wifiLostMs = 0;
    setStatusLed(LOW);
    printSystemTelemetry();
  }
}

void setup() {
  // 160 MHz keeps the chip cool with plenty of headroom.
  setCpuFrequencyMhz(160);

  Serial.begin(115200);
  delay(1000);

  if (ledPin >= 0) {
    pinMode(ledPin, OUTPUT);
    digitalWrite(ledPin, LOW);
  }
  pinMode(btnResetPin, INPUT_PULLUP);

  Serial.println("\n=====================================================");
  Serial.println("   S_TOUCH_PRO " STPRO_VERSION " starting");
  Serial.printf("   CPU: %s | Cores: %d | Freq: %d MHz\n",
                ESP.getChipModel(), ESP.getChipCores(), ESP.getCpuFreqMHz());
  Serial.println("=====================================================");

  initCpuMonitor();
  initMemoria();

  if (wifi_ssid.length() > 0) {
    wifiVisualState = WIFI_VISUAL_CONNECTING;
    Serial.println("[WIFI] Connecting to: " + wifi_ssid);
    WiFi.setHostname("STPro");
    WiFi.mode(WIFI_STA);
    WiFi.STA.setHostname("STPro");
    WiFi.setAutoReconnect(true);
    WiFi.enableIPv6();
    // Scan every channel and join the access point with the BEST signal
    // (by default the ESP32 joins the first one it finds with that name).
    WiFi.setScanMethod(WIFI_ALL_CHANNEL_SCAN);
    WiFi.setSortMethod(WIFI_CONNECT_AP_BY_SIGNAL);
    WiFi.begin(wifi_ssid.c_str(), wifi_pass.c_str());

    int tries = 0;
    setStatusLed(HIGH);
    while (WiFi.status() != WL_CONNECTED && tries < 25) {
      delay(400);
      Serial.print(".");
      tries++;
    }
    Serial.println();
  }

  if (WiFi.status() == WL_CONNECTED) {
    wifiVisualState = WIFI_VISUAL_CONNECTED;
    Serial.print("[WIFI] Connected. ESP32 IP: ");
    Serial.println(WiFi.localIP());

    WiFi.setSleep(false);   // no radio power save: lowest latency
    applyTimeZone();        // NTP + time zone chosen in the WebApp

    // If DHCP gave the ESP32 a new IP, the speakers are re-pointed automatically.
    extern void checkEspIpGuardian(const String& currentEspIp);
    checkEspIpGuardian(WiFi.localIP().toString());

    iniciarApp();
    setStatusLed(LOW);
    printSystemTelemetry();
  } else {
    Serial.println("[WIFI] Could not connect (or no network saved): starting the setup portal");
    modoPortal = true;
    iniciarPortal();
    setStatusLed(HIGH);
  }
}

void loop() {
  // 1. Factory-reset button (hold > 3 s)
  if (digitalRead(btnResetPin) == LOW) {
    if (!buttonHeld) {
      buttonDownMs = millis();
      buttonHeld = true;
    } else if (millis() - buttonDownMs > 3000) {
      Serial.println("\n[RESET] Button held: erasing all settings...");
      setStatusLed(HIGH);
      setRgbColor(40, 0, 0);
      borrarMemoria();
      delay(600);
      ESP.restart();
    }
  } else {
    buttonHeld = false;
  }

  // 2. Settings clone over USB: one line "CLONE_NVS:{json}"
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    line.trim();
    if (line.startsWith("CLONE_NVS:")) {
      extern bool importarMemoriaJson(const String& json);
      if (importarMemoriaJson(line.substring(10))) {
        Serial.println("\n[CLONE USB] Settings imported. Rebooting...\n");
        delay(1000);
        ESP.restart();
      } else {
        Serial.println("\n[CLONE USB] Invalid JSON.\n");
      }
    }
  }

  // 3. Servers and Wi-Fi supervision
  if (modoPortal) {
    loopPortal();
    return;
  }

  speakerSetupTick();   // new-speaker wizard (may leave the home network for ~1-2 min)
  wifiSupervisor();

  if (WiFi.status() != WL_CONNECTED) {
    delay(15);
    return;
  }

  // 1 Hz heartbeat on the status LED
  unsigned long now = millis();
  if (now - lastBlinkMs >= 1000) {
    lastBlinkMs = now;
    ledOn = !ledOn;
    setStatusLed(ledOn ? HIGH : LOW);
  }

  loopApp();
  delay(5);   // yield to FreeRTOS

  static unsigned long lastHealthReport = 0;
  if (millis() - lastHealthReport >= 300000) {
    lastHealthReport = millis();
    printSystemTelemetry();
  }

  extern void supervisorMantenimientoSemanal();
  supervisorMantenimientoSemanal();   // optional weekly preventive reboot
}
