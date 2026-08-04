# Smart Irrigation System

> **Note:** this standalone irrigation firmware has been superseded by
> [**smart-agriculture-system**](https://github.com/FURYBALA/smart-agriculture-system),
> the full team project this was originally part of — irrigation +
> on-device disease detection + a Flutter app, properly credited to
> all three team members. This repo is kept as-is as a smaller,
> single-purpose reference.

Automatic plant watering on an ESP32-CAM. Reads soil moisture and
ambient temperature/humidity, and drives a relay-controlled pump when
the soil drops below a set threshold — no cloud dependency required to
run.

## Problem

Fixed-schedule irrigation over- or under-waters crops because it
ignores actual soil conditions. This closes the loop: it waters only
when the soil is actually dry, and stops on a timer instead of relying
on a human to remember.

## Features

- Soil moisture + DHT11 temperature/humidity sensing
- Automatic relay-controlled pump, non-blocking (sensor reads and
  status logging keep running while the pump is on)
- Configurable dry threshold, pump run-time, and a cooldown period
  between waterings to prevent short-cycling on noisy readings
- Runs fully standalone — no WiFi required
- Optional Alexa / Google Home voice control (SinricPro), off by default

## Hardware

- ESP32-CAM (AI-Thinker)
- DHT11 temperature/humidity sensor
- Capacitive soil moisture sensor
- Single-channel relay module + 5V water pump

Full wiring table: [`docs/wiring.md`](docs/wiring.md)

## Getting started

1. Install the **DHT sensor library** (Adafruit) via the Arduino Library
   Manager, plus **Adafruit Unified Sensor**.
2. Flash `firmware/calibrate_soil_sensor` first and record your
   sensor's dry/wet raw ADC values (see the sketch header).
3. Put those values into `SOIL_RAW_DRY` / `SOIL_RAW_WET` in
   `firmware/smart_irrigation/config.h`.
4. Wire the hardware per [`docs/wiring.md`](docs/wiring.md).
5. Flash `firmware/smart_irrigation` and open the Serial Monitor at
   115200 baud.

### Optional: voice control

Set `ENABLE_VOICE_CONTROL` to `1` in `config.h`, fill in your WiFi and
[SinricPro](https://portal.sinric.pro) credentials in `voice_control.h`,
and re-flash. The pump then also responds to an Alexa/Google Home
switch device, on top of automatic soil-based watering.

## Project structure

```
firmware/
  smart_irrigation/       — main sketch
    smart_irrigation.ino
    config.h               pins, calibration, thresholds, timing
    voice_control.h         optional SinricPro integration
  calibrate_soil_sensor/  — flash first, to calibrate your sensor
docs/
  wiring.md
```

## License

MIT — see [LICENSE](LICENSE).
