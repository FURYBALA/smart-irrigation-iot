#pragma once
// ============================================================
//  Optional Alexa / Google Home voice control for the pump switch,
//  via the SinricPro cloud SDK. Only compiled when
//  ENABLE_VOICE_CONTROL is set to 1 in config.h.
//
//  Setup:
//    1. Create a free device at https://portal.sinric.pro
//    2. Install: SinricPro, ArduinoJson, WebSockets (via Library Manager)
//    3. Fill in WIFI_SSID / WIFI_PASSWORD / SINRIC_APP_KEY /
//       SINRIC_APP_SECRET / SINRIC_PUMP_DEVICE_ID below
// ============================================================
#include "config.h"

#if ENABLE_VOICE_CONTROL

#include <WiFi.h>
#include <SinricPro.h>
#include <SinricProSwitch.h>
#include <functional>

#define WIFI_SSID            "your-wifi-ssid"
#define WIFI_PASSWORD         "your-wifi-password"
#define SINRIC_APP_KEY        "your-sinric-app-key"
#define SINRIC_APP_SECRET     "your-sinric-app-secret"
#define SINRIC_PUMP_DEVICE_ID "your-pump-switch-device-id"

using PumpStartFn = std::function<void()>;
using PumpSetFn   = std::function<void(bool)>;

static PumpStartFn g_onVoiceStart;
static PumpSetFn   g_onVoiceSet;

static bool handlePumpSwitch(const String &deviceId, bool &state) {
  if (deviceId != SINRIC_PUMP_DEVICE_ID) return false;

  if (state && g_onVoiceStart) g_onVoiceStart();
  if (!state && g_onVoiceSet) g_onVoiceSet(false);

  Serial.printf("[voice] Pump switch requested: %s\n", state ? "ON" : "OFF");
  return true;
}

static void connectWiFi() {
  WiFi.setSleep(false);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("[wifi] Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println(" connected");
}

// onStart:      called when a voice command turns the pump on
// onSetPumpOff: called when a voice command turns the pump off
inline void voiceControlBegin(PumpStartFn onStart, PumpSetFn onSetPumpOff) {
  g_onVoiceStart = onStart;
  g_onVoiceSet = onSetPumpOff;

  connectWiFi();

  SinricProSwitch &pump = SinricPro[SINRIC_PUMP_DEVICE_ID];
  pump.onPowerState(handlePumpSwitch);

  SinricPro.onConnected([] { Serial.println("[sinric] Connected"); });
  SinricPro.onDisconnected([] { Serial.println("[sinric] Disconnected"); });
  SinricPro.begin(SINRIC_APP_KEY, SINRIC_APP_SECRET);
}

inline void voiceControlLoop() {
  SinricPro.handle();
}

#endif // ENABLE_VOICE_CONTROL
