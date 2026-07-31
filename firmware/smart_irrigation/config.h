#pragma once

// ============================================================
//  Hardware pins — chosen to be safe on ESP32-CAM (AI-Thinker).
//  Also valid unmodified on a plain ESP32 dev board.
// ============================================================
#define DHT_PIN     13   // DHT11 data pin
#define DHT_TYPE    DHT11
#define SOIL_PIN    32   // Capacitive soil moisture sensor, ADC-capable pin
#define RELAY_PIN   12   // Relay signal pin driving the pump

// Set to match your relay module. Most low-cost single-channel relay
// boards are active-LOW (signal LOW = relay energized = pump ON).
#define RELAY_ACTIVE_LOW true

// ============================================================
//  Soil sensor calibration
//  ------------------------------------------------------------
//  Every capacitive soil sensor reads slightly differently. Flash
//  firmware/calibrate_soil_sensor first: note the raw ADC value with
//  the probe fully dry (in air) and fully submerged in water, then
//  set the two values below.
// ============================================================
#define SOIL_RAW_DRY  4095   // raw analogRead() value in dry air
#define SOIL_RAW_WET  1800   // raw analogRead() value fully submerged

#define SOIL_DRY_THRESHOLD_PCT 40   // start watering below this %

// ============================================================
//  Timing
// ============================================================
#define SENSOR_READ_INTERVAL_MS   10000UL   // read sensors every 10s
#define STATUS_PRINT_INTERVAL_MS   2000UL   // print status every 2s
#define PUMP_RUN_MS                5000UL   // pump on-time per watering cycle
#define PUMP_COOLDOWN_MS         300000UL   // 5 min minimum between waterings
                                             // (prevents short-cycling if the
                                             // sensor is noisy near the threshold)

// ============================================================
//  Optional: Alexa / Google Home voice control via SinricPro.
//  Off by default — this sketch runs fully standalone without it.
//  To enable: set to 1 and fill in your credentials in voice_control.h
// ============================================================
#define ENABLE_VOICE_CONTROL 0
