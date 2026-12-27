#ifndef STPRO_VERSION_H
#define STPRO_VERSION_H

// Single source of the firmware version (boot log, /api/sysinfo, /info, OTA page and WebApp).
#define STPRO_VERSION "V15.0.2"

// Only the native SoundTouch mode is built (presets live in the speaker, the ESP32 is its local server).
#define STPRO_BOSE_ONLY true

// ---------------------------------------------------------------------------------------------
// Spotify sign-in bridge
// Spotify only redirects to an https page, so a tiny static page hosted on GitHub Pages
// (docs/callback.html in this repository) receives the authorization code and hands it to the
// ESP32 on your home network. Nothing is stored on that page. Register THIS exact address as
// "Redirect URI" in your Spotify app (developer.spotify.com > your app > Settings).
// If you fork the project and host your own copy of callback.html, change it here.
// ---------------------------------------------------------------------------------------------
#ifndef STPRO_OAUTH_REDIRECT
#define STPRO_OAUTH_REDIRECT "https://morris-v.github.io/S_TOUCH_PRO/callback.html"
#endif

// Optional "1-Click" Client ID (a public Spotify app owned by whoever builds the firmware).
// Uses PKCE, so no secret is ever embedded. Empty = the 1-Click button is hidden and every user
// links with their own Spotify app (Client ID, with or without Client Secret).
// Note: a Spotify app in "Development mode" only accepts up to 5 users (since March 2026) that the app owner adds
// in the Spotify dashboard (User Management).
#ifndef STPRO_PUBLIC_SPOTIFY_CLIENT_ID
#define STPRO_PUBLIC_SPOTIFY_CLIENT_ID ""
#endif

// USB serial log (115200 baud). On by default so problems can be followed from boot.
// Set to 0 to save ~24 KB of flash. The WebApp log (/logs) is not affected.
#ifndef STPRO_SERIAL_LOG
#define STPRO_SERIAL_LOG 1
#endif
#if !STPRO_SERIAL_LOG
#include <Arduino.h>
struct StproNullSerial : public Print {
  size_t write(uint8_t) override { return 0; }
  void begin(...) {}
  void end() {}
  int available() { return 0; }
  int read() { return -1; }
  int peek() { return -1; }
  void flush() {}
  void setDebugOutput(bool) {}
  String readStringUntil(char) { return String(); }
  String readString() { return String(); }
  template <typename... A> size_t printf(const char*, A...) { return 0; }
  template <typename T> size_t print(const T&) { return 0; }
  template <typename T> size_t print(const T&, int) { return 0; }
  template <typename T> size_t println(const T&) { return 0; }
  template <typename T> size_t println(const T&, int) { return 0; }
  size_t println() { return 0; }
  template <typename T> size_t write(const T&) { return 0; }
  size_t write(const uint8_t*, size_t) { return 0; }
  operator bool() const { return true; }
};
static StproNullSerial stproNullSerial;
#undef Serial
#define Serial stproNullSerial
#endif
#endif
