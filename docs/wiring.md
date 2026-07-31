# Wiring

Board: ESP32-CAM (AI-Thinker). The camera module is not used by this
project — these GPIOs were chosen specifically because they're free on
the ESP32-CAM (it reserves several pins for the camera and SD card).
The same wiring works unmodified on a plain ESP32 dev board.

| Component | Signal | ESP32-CAM Pin |
|---|---|---|
| DHT11 | VCC | 3.3V |
| DHT11 | GND | GND |
| DHT11 | DATA | GPIO13 |
| Capacitive soil moisture sensor | VCC | 3.3V |
| Capacitive soil moisture sensor | GND | GND |
| Capacitive soil moisture sensor | AOUT | GPIO32 |
| Relay module | VCC | 5V |
| Relay module | GND | GND |
| Relay module | IN | GPIO12 |
| Water pump | + / − | Relay COM / NO, in series with pump power supply |

## Notes

- **Power the pump from its own supply**, switched through the relay's
  COM/NO contacts — never power a pump directly from the ESP32's 3.3V/5V
  rail.
- **Relay logic**: most low-cost single-channel relay boards are
  active-LOW (a LOW signal energizes the relay). Set `RELAY_ACTIVE_LOW`
  in `config.h` to match your module — if the pump runs immediately on
  boot instead of staying off, flip this value.
- **Programming the ESP32-CAM**: it has no onboard USB. Use an FTDI/USB-
  serial adapter wired to U0R/U0T, bridge GPIO0 to GND before power-up to
  enter flashing mode, then disconnect GPIO0 from GND and reset to run
  normally.
- **Soil sensor calibration is required** — see
  `firmware/calibrate_soil_sensor`. Capacitive sensors vary between
  units; the default `SOIL_RAW_DRY` / `SOIL_RAW_WET` values in
  `config.h` are starting points, not guaranteed values for your sensor.
