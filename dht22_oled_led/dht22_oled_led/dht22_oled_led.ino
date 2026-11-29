#include <U8g2lib.h>
#include <Wire.h>
#include "DHT.h"

#define DHTPIN 4   // 레오나르도는 D2·D3이 I2C(SDA·SCL)라서 D4 사용
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// 1.3인치 I2C OLED (SH1106 128x64), 페이지 버퍼 모드(RAM 절약)
U8G2_SH1106_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
// 화면이 2픽셀 밀리거나 깨지면 SSD1306 칩입니다. 위 줄 대신 아래 줄을 쓰세요.
// U8G2_SSD1306_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

// 16x16 한글 비트맵: 온, 도, 습
static const unsigned char ko_on[] U8X8_PROGMEM = {
  0xF0, 0x07, 0xF8, 0x0F, 0x1C, 0x1C, 0x1C, 0x1C,
  0xF8, 0x0F, 0xF0, 0x07, 0xC0, 0x00, 0xFE, 0x3F,
  0xFE, 0x3F, 0x00, 0x00, 0x0C, 0x00, 0x0C, 0x00,
  0x0C, 0x00, 0xFC, 0x1F, 0xFC, 0x0F, 0x00, 0x00,
};
static const unsigned char ko_do[] U8X8_PROGMEM = {
  0x00, 0x00, 0xFC, 0x0F, 0xFC, 0x1F, 0x0C, 0x00,
  0x0C, 0x00, 0x0C, 0x00, 0x0C, 0x00, 0xFC, 0x1F,
  0xFC, 0x1F, 0xC0, 0x00, 0xC0, 0x00, 0xC0, 0x00,
  0xFE, 0x3F, 0xFE, 0x3F, 0x00, 0x00, 0x00, 0x00,
};
static const unsigned char ko_seup[] U8X8_PROGMEM = {
  0xC0, 0x00, 0xC0, 0x01, 0xE0, 0x01, 0xF0, 0x03,
  0x3C, 0x1F, 0x1C, 0x1C, 0x00, 0x00, 0xFE, 0x3F,
  0xFE, 0x3F, 0x08, 0x08, 0x0C, 0x0C, 0xFC, 0x0F,
  0xFC, 0x0F, 0x0C, 0x0C, 0xFC, 0x0F, 0xFC, 0x0F,
};

float lastT = NAN, lastH = NAN;
bool sensorOk = false;

// "온도", "습도" 라벨 그리기
void drawLabel(int y, const unsigned char* first) {
  u8g2.drawXBMP(0, y, 16, 16, first);
  u8g2.drawXBMP(16, y, 16, 16, ko_do);
}

void drawScreen() {
  char buf[8];
  u8g2.firstPage();
  do {
    if (!sensorOk) {
      u8g2.setFont(u8g2_font_helvB12_tr);
      u8g2.drawStr(10, 38, "Sensor Error");
      continue;
    }

    // 1행: 온도
    drawLabel(6, ko_on);
    dtostrf(lastT, 1, 1, buf);                 // 예: 23.0
    u8g2.setFont(u8g2_font_logisoso20_tn);
    u8g2.drawStr(42, 26, buf);
    int x = 42 + u8g2.getStrWidth(buf) + 4;
    u8g2.drawCircle(x + 2, 9, 2);              // ° 기호
    u8g2.setFont(u8g2_font_helvB12_tr);
    u8g2.drawStr(x + 6, 26, "C");

    // 2행: 습도
    drawLabel(40, ko_seup);
    itoa((int)(lastH + 0.5), buf, 10);         // 예: 45
    u8g2.setFont(u8g2_font_logisoso20_tn);
    u8g2.drawStr(42, 60, buf);
    x = 42 + u8g2.getStrWidth(buf) + 4;
    u8g2.setFont(u8g2_font_helvB12_tr);
    u8g2.drawStr(x, 60, "%");
  } while (u8g2.nextPage());
}

// 3색 신호등 모듈 (빨강-노랑-초록 순서로 번갈아 점등)
#define LED_RED    5
#define LED_YELLOW 6
#define LED_GREEN  7


const int ledPins[3] = {LED_RED, LED_YELLOW, LED_GREEN};
const unsigned long LED_INTERVAL = 500;     // 신호등 전환 간격(ms)
const unsigned long SENSOR_INTERVAL = 2000; // 센서 측정 간격(ms), DHT22는 최소 2초

unsigned long lastLedTime = 0;
unsigned long lastSensorTime = 0;
int ledStep = 0;

void updateLeds() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(ledPins[i], i == ledStep ? HIGH : LOW);
  }
  ledStep = (ledStep + 1) % 3;
}

void readSensor() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();  // 섭씨(℃)

  if (isnan(h) || isnan(t)) {
    sensorOk = false;
    Serial.println("센서 읽기 실패! 배선을 확인하세요.");
  } else {
    sensorOk = true;
    lastT = t;
    lastH = h;
    Serial.print("온도: ");
    Serial.print(t, 1);
    Serial.print(" ℃\t");
    Serial.print("습도: ");
    Serial.print(h, 0);
    Serial.println(" %");
  }

  drawScreen();
}

void setup() {
  Serial.begin(9600);
  while (!Serial && millis() < 3000);  // 레오나르도: USB 시리얼 연결 대기(최대 3초)
  Serial.println("DHT22 온습도 측정 시작");

  for (int i = 0; i < 3; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }

  dht.begin();
  u8g2.setI2CAddress(0x3C * 2);  // 진단 결과: SH1106 @ 0x3C
  u8g2.begin();
}

// delay() 없이 millis()로 신호등과 센서를 각자 주기로 동작
void loop() {
  unsigned long now = millis();

  if (now - lastLedTime >= LED_INTERVAL) {
    lastLedTime = now;
    updateLeds();
  }

  if (now - lastSensorTime >= SENSOR_INTERVAL) {
    lastSensorTime = now;
    readSensor();
  }
}