// VoltTemp - AC/DC voltmeter with DS18B20 temperature on a 20x4 LCD
// Steve Spence (KK4HFJ) - https://kk4hfj.com/
// 2026 cleanup of the 2013 Instructable "Digital Arduino Voltmeter with Temperature".
// Same wiring as the original; see README.md for the review notes.
//
// Wiring (unchanged):
//   LCD RS,E,D4..D7 -> D7, D8, D9, D10, D11, D12
//   DS18B20 data -> D3 (4.7k pull-up to +5 V), GND -> D2, +5 V -> D6
//   Divider mid-point -> A0 (5.1 V zener A0 to GND)

#include <OneWire.h>
#include <DallasTemperature.h>
#include <LiquidCrystal.h>

// ---- user settings ----------------------------------------------------
const float VOLTS_AT_FULL_SCALE = 29.0;   // input volts that give 5.00 V at A0 (calibrate with your DMM)
const uint8_t SAMPLES = 16;               // ADC readings averaged per update
const uint16_t UPDATE_MS = 500;
// -------------------------------------------------------------------------

const uint8_t ONE_WIRE_BUS = 3;
const uint8_t TEMP_GND_PIN = 2;
const uint8_t TEMP_VCC_PIN = 6;
const uint8_t VOLT_PIN = A0;

LiquidCrystal lcd(7, 8, 9, 10, 11, 12);
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
DeviceAddress probe;          // found automatically at start-up, no address finder sketch needed
bool haveProbe = false;

// Print a value right-aligned in a fixed-width field so old digits never linger
void printField(float v, uint8_t width, uint8_t decimals) {
  char buf[12];
  dtostrf(v, width, decimals, buf);
  lcd.print(buf);
}

float readVolts() {
  uint32_t sum = 0;
  for (uint8_t i = 0; i < SAMPLES; i++) sum += analogRead(VOLT_PIN);
  return (sum / (float)SAMPLES) * VOLTS_AT_FULL_SCALE / 1023.0;
}

void setup() {
  Serial.begin(9600);
  pinMode(TEMP_VCC_PIN, OUTPUT);
  pinMode(TEMP_GND_PIN, OUTPUT);
  digitalWrite(TEMP_VCC_PIN, HIGH);   // spare pins power the probe, keeps its cable intact
  digitalWrite(TEMP_GND_PIN, LOW);
  delay(50);

  lcd.begin(20, 4);
  sensors.begin();
  haveProbe = sensors.getAddress(probe, 0);
  if (haveProbe) sensors.setResolution(probe, 10);

  lcd.setCursor(0, 0); lcd.print("VAC");
  lcd.setCursor(0, 2); lcd.print("Temp "); lcd.print((char)223); lcd.print("C");
  lcd.setCursor(0, 3); lcd.print("Temp "); lcd.print((char)223); lcd.print("F");
}

void loop() {
  float volts = readVolts();
  lcd.setCursor(8, 0);
  printField(volts, 6, 1);

  float tc = DEVICE_DISCONNECTED_C;
  if (haveProbe) {
    sensors.requestTemperatures();
    tc = sensors.getTempC(probe);
  }
  bool ok = tc != DEVICE_DISCONNECTED_C && tc != 85.0;   // 85.0 = power-on reset value, not a reading
  lcd.setCursor(8, 2);
  if (ok) printField(tc, 6, 1); else lcd.print("  ----");
  lcd.setCursor(8, 3);
  if (ok) printField(DallasTemperature::toFahrenheit(tc), 6, 1); else lcd.print("  ----");

  Serial.print(volts, 1); Serial.print(',');
  if (ok) Serial.println(tc, 2); else Serial.println(F("nan"));

  delay(UPDATE_MS);
}
