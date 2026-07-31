/*
  Smart Irrigation System — ESP32-CAM
  ------------------------------------
  Reads temperature/humidity (DHT11) and soil moisture (capacitive sensor),
  and drives a relay-controlled water pump automatically when the soil
  drops below a configurable threshold.

  Runs fully offline — no WiFi or cloud dependency required. Voice control
  via SinricPro (Alexa / Google Home) is available as an optional module;
  see voice_control.h.

  Board: ESP32-CAM (AI-Thinker). Camera peripheral is not used by this
  sketch — pins below are chosen specifically to avoid the camera's
  reserved GPIOs, so this also runs unmodified on a plain ESP32 dev board.

  Required library: DHT sensor library by Adafruit (+ Adafruit Unified Sensor)
*/

#include <DHT.h>
#include "config.h"

#if ENABLE_VOICE_CONTROL
  #include "voice_control.h"
#endif

DHT dht(DHT_PIN, DHT_TYPE);

// ---- Runtime state ----
float temperatureC = NAN;
float humidityPct = NAN;
int soilMoisturePct = 0;

enum PumpState { PUMP_IDLE, PUMP_RUNNING };
PumpState pumpState = PUMP_IDLE;
unsigned long pumpStartedAt = 0;
unsigned long pumpLastFinishedAt = 0;

unsigned long lastSensorReadAt = 0;
unsigned long lastStatusPrintAt = 0;

// ---- Pump control (relay-safe: HIGH/LOW mapped through RELAY_ACTIVE_LOW) ----
void setPump(bool on) {
  bool level = RELAY_ACTIVE_LOW ? !on : on;
  digitalWrite(RELAY_PIN, level ? HIGH : LOW);
}

void startPump() {
  if (pumpState == PUMP_RUNNING) return;

  unsigned long sinceLastRun = millis() - pumpLastFinishedAt;
  if (pumpLastFinishedAt != 0 && sinceLastRun < PUMP_COOLDOWN_MS) {
    Serial.printf("[pump] Skipped — cooldown active (%lus remaining)\n",
                  (PUMP_COOLDOWN_MS - sinceLastRun) / 1000);
    return;
  }

  Serial.println("[pump] Soil is dry — starting pump");
  setPump(true);
  pumpState = PUMP_RUNNING;
  pumpStartedAt = millis();
}

// Non-blocking: call every loop() iteration. Stops the pump on its own
// once PUMP_RUN_MS has elapsed, without freezing sensor reads elsewhere.
void servicePump() {
  if (pumpState != PUMP_RUNNING) return;
  if (millis() - pumpStartedAt >= PUMP_RUN_MS) {
    setPump(false);
    pumpState = PUMP_IDLE;
    pumpLastFinishedAt = millis();
    Serial.println("[pump] Watering complete — pump stopped");
  }
}

// ---- Sensors ----
void readSensors() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  if (!isnan(h) && !isnan(t)) {
    humidityPct = h;
    temperatureC = t;
  } else {
    Serial.println("[dht] Read failed — keeping last known good values");
  }

  int raw = analogRead(SOIL_PIN);
  long pct = map(raw, SOIL_RAW_DRY, SOIL_RAW_WET, 0, 100);
  soilMoisturePct = constrain((int)pct, 0, 100);
}

void printStatus() {
  Serial.printf(
    "Temp: %.1f C  |  Humidity: %.1f %%  |  Soil: %d %%  |  Pump: %s\n",
    temperatureC, humidityPct, soilMoisturePct,
    pumpState == PUMP_RUNNING ? "ON" : "OFF");
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("\nSmart Irrigation System — booting");

  pinMode(RELAY_PIN, OUTPUT);
  setPump(false); // pump must default OFF before anything else runs

  pinMode(SOIL_PIN, INPUT);
  dht.begin();

#if ENABLE_VOICE_CONTROL
  voiceControlBegin(startPump, [](bool on) { if (!on) setPump(false); });
#endif

  Serial.println("System online.\n");
}

void loop() {
#if ENABLE_VOICE_CONTROL
  voiceControlLoop();
#endif

  if (millis() - lastSensorReadAt >= SENSOR_READ_INTERVAL_MS) {
    lastSensorReadAt = millis();
    readSensors();

    if (soilMoisturePct < SOIL_DRY_THRESHOLD_PCT) {
      startPump();
    }
  }

  servicePump();

  if (millis() - lastStatusPrintAt >= STATUS_PRINT_INTERVAL_MS) {
    lastStatusPrintAt = millis();
    printStatus();
  }
}
