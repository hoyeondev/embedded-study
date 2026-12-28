// Sharp GP2Y1010AU0F dust sensor + QAPASS 1602 I2C LCD - Arduino Leonardo
//
// NOTE: On Leonardo, I2C uses D2 (SDA) and D3 (SCL).
//       So the dust sensor LED pin is moved from D2 to D7.
//
// Dust sensor (connector pin -> Leonardo)
//   1 V-LED  -> 150 ohm -> 5V   (+ 220uF: + to pin 1, - to GND)
//   2 LED-GND-> GND
//   3 LED    -> D7   (moved from D2)
//   4 S-GND  -> GND
//   5 Vo     -> A0
//   6 Vcc    -> 5V
//
// LCD I2C backpack -> Leonardo
//   GND -> GND,  VCC -> 5V,  SDA -> D2 (SDA),  SCL -> D3 (SCL)
//
// Library: "LiquidCrystal I2C" by Frank de Brabander (Library Manager)

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);   // if blank, try 0x3F

const int LED_PIN = 7;
const int VO_PIN  = A0;

const float VCC         = 5.0;
const float SENSITIVITY = 0.005;      // V per ug/m3 (datasheet typ.)
float       vClean      = 0.60;       // clean-air output, auto-adjusted

const int SAMPLES = 20;

float readVoltageOnce() {
  digitalWrite(LED_PIN, LOW);         // LED ON
  delayMicroseconds(280);
  int raw = analogRead(VO_PIN);
  digitalWrite(LED_PIN, HIGH);        // LED OFF
  delayMicroseconds(9600);
  return raw * VCC / 1024.0;
}

const char* grade(float d) {          // rough PM-style grade
  if (d <= 30)  return "GOOD";
  if (d <= 80)  return "NORMAL";
  if (d <= 150) return "BAD";
  return "V.BAD";
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);

  Serial.begin(9600);
  unsigned long t0 = millis();
  while (!Serial && millis() - t0 < 3000) {}

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Dust Sensor");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(1500);
  lcd.clear();
}

void loop() {
  float sum = 0;
  for (int i = 0; i < SAMPLES; i++) sum += readVoltageOnce();
  float v = sum / SAMPLES;

  if (v < vClean) vClean = v;

  float dust = (v - vClean) / SENSITIVITY;
  if (dust < 0) dust = 0;

  // LCD line 1: dust value
  lcd.setCursor(0, 0);
  lcd.print("Dust:");
  lcd.print(dust, 0);
  lcd.print(" ug/m3   ");

  // LCD line 2: voltage + grade
  lcd.setCursor(0, 1);
  lcd.print(v, 2);
  lcd.print("V ");
  lcd.print(grade(dust));
  lcd.print("        ");

  // Serial (same as before)
  Serial.print("Vo: ");
  Serial.print(v, 3);
  Serial.print(" V  | baseline: ");
  Serial.print(vClean, 3);
  Serial.print(" V  | dust: ");
  Serial.print(dust, 1);
  Serial.println(" ug/m3");

  delay(800);
}