#include <OneWire.h>
#include <DallasTemperature.h>

#define ONE_WIRE_BUS 7
const int relejs = 5;

// Relay pin levels (swap these if your relay module is active-LOW)
const int RELEJS_ON  = HIGH;
const int RELEJS_OFF = LOW;

const float TEMP_ON  = 37.0;  // heater turns ON at or below this
const float TEMP_OFF = 40.0;  // heater turns OFF at or above this

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

bool sildisana = false;  // current heater state

void setup() {
  sensors.begin();
  Serial.begin(9600);
  pinMode(relejs, OUTPUT);
  digitalWrite(relejs, RELEJS_OFF);
}

void loop() {
  sensors.requestTemperatures();
  float temp = sensors.getTempCByIndex(0);

  // Sensor error (disconnected = -127, not ready = 85): heater off for safety
  if (temp == DEVICE_DISCONNECTED_C || temp == 85.0) {
    sildisana = false;
    digitalWrite(relejs, RELEJS_OFF);
    Serial.println("Sensora kluda! Sildisana izslegta.");
    delay(1000);
    return;
  }

  // Cycle between 37 and 40: between them, keep the current state
  if (temp <= TEMP_ON) {
    sildisana = true;
  } else if (temp >= TEMP_OFF) {
    sildisana = false;
  }
  digitalWrite(relejs, sildisana ? RELEJS_ON : RELEJS_OFF);

  Serial.print("Temperatūra: ");
  Serial.print(temp);
  Serial.print("C  Relejs: ");
  Serial.println(sildisana ? "ON" : "OFF");

  delay(1000);
}
