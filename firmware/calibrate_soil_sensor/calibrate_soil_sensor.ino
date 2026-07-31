/*
  Soil Sensor Calibration Helper
  -------------------------------
  Flash this before the main sketch. Watch the Serial Monitor (115200 baud):

    1. Hold the probe in open air (fully dry) and note the printed value.
    2. Submerge the probe tip in a glass of water and note the printed value.

  Put those two numbers into SOIL_RAW_DRY and SOIL_RAW_WET in
  firmware/smart_irrigation/config.h — every sensor reads differently,
  so this step isn't optional.
*/

const int SOIL_PIN = 32;

void setup() {
  Serial.begin(115200);
}

void loop() {
  int raw = analogRead(SOIL_PIN);
  Serial.printf("Raw ADC: %d\n", raw);
  delay(500);
}
