# Arduino Leonardo: DHT22 온습도 + 1.3" OLED + 3색 신호등 LED

DHT22로 온도와 습도를 측정해서 1.3인치 I2C OLED에 **한글 라벨**(온도/습도)로 표시한다. 동시에 3색 신호등 LED를 **빨강 → 노랑 → 초록** 순서로 번갈아 점등한다.

![board](https://img.shields.io/badge/board-Arduino%20Leonardo-00979D) ![sensor](https://img.shields.io/badge/sensor-DHT22-blue) ![display](https://img.shields.io/badge/display-SH1106%20128x64-lightgrey)


<p align="center">
  <img width="49%" alt="KakaoTalk_20261129_172651927" src="https://github.com/user-attachments/assets/e410e95d-a49b-4799-8b11-74a0ecc1a790" />
<img width="49%" alt="KakaoTalk_20261129_172657473" src="https://github.com/user-attachments/assets/12f7fd0b-4cab-4026-893b-fac4a1197a7e" />

</p>

---

## 1. 폴더 구조

```
.
├── README.md
├── dht22_oled_led/
│   └── dht22_oled_led.ino     # 메인 스케치
```

> Arduino IDE는 `.ino` 파일 이름과 폴더 이름이 같아야 열 수 있다.

---

## 2. 부품 목록

| 부품 | 사양 | 비고 |
|---|---|---|
| Arduino Leonardo | ATmega32U4 | **I2C가 D2(SDA), D3(SCL)** |
| DHT22 | 4핀 단품, 흰색 | |
| 1.3" I2C OLED | 128×64, **SH1106**, 주소 **0x3C** | 핀 순서: VDD, GND, SCK, SDA |
| 3색 신호등 LED 모듈 | R / Y / G + GND |  |
| 브레드보드, 점퍼선 | | 전원 레일 분배용 |

---

## 3. 핀 맵 (한눈에 보기)

| 레오나르도 핀 | 연결 대상 | 용도 |
|---|---|---|
| **D2** | OLED `SDA` | I2C 데이터 |
| **D3** | OLED `SCK` | I2C 클럭 |
| **D4** | DHT22 `DATA` (2번 핀) | 온습도 데이터 |
| **D5** | 신호등 `R` | 빨강 LED |
| **D6** | 신호등 `G` | 초록 LED |
| **D7** | 신호등 `Y` | 노랑 LED |
| **5V** | 브레드보드 + 레일 | DHT22 전원 |
| **3.3V** | OLED `VDD` | OLED 전원 |
| **GND** | 브레드보드 − 레일 | 공통 GND |

---

## 4. 배선 상세

### 4-1. DHT22 (4핀 단품)

센서의 구멍 난 앞면을 보고 **왼쪽부터** 1~4번이다.

```
   ┌─────────┐
   │ ▒▒▒▒▒▒▒ │
   │ ▒ DHT22 │
   │ ▒▒▒▒▒▒▒ │
   └─┬──┬──┬─┘
     1  2  3
    VCC DATA GND
```

| DHT22 핀 | 연결 |
|---|---|
| 1 VCC | 5V |
| 2 DATA | **D4** |
| 3 GND | GND |

### 4-2. 1.3" I2C OLED

| OLED 핀 | 레오나르도 |
|---|---|
| VDD | 3.3V (5V도 가능) |
| GND | GND |
| SCK | **D3** (또는 AREF 옆 `SCL` 핀) |
| SDA | **D2** (또는 AREF 옆 `SDA` 핀) |

### 4-3. 3색 신호등 LED 모듈

| 모듈 핀 | 레오나르도 |
|---|---|
| R | D5 |
| G | D6 |
| Y | D7 |
| GND | GND |

### 4-4. 전체 배선 개념도

```
                  Arduino Leonardo
               ┌──────────────────┐
    OLED SDA ──┤ D2 (SDA)     5V  ├────────────── DHT22 1 (VCC)
    OLED SCK ──┤ D3 (SCL)         │     
               │                  │      
               │ D4               ├────────────── DHT22 2 (DATA)
               │                  │
      LED R ───┤ D5         3.3V  ├─────────────── OLED VDD
      LED G ───┤ D6               │
      LED Y ───┤ D7          GND  ├──┬──────────── DHT22 4 (GND)
               └──────────────────┘  ├──────────── OLED GND
                                     └──────────── LED 모듈 GND
```


---

## 5. 필요한 라이브러리

Arduino IDE의 **라이브러리 매니저**(`Ctrl+Shift+I`)에서 설치한다.

| 라이브러리 | 제작자 | 용도 |
|---|---|---|
| DHT sensor library | Adafruit | DHT22 읽기 |
| Adafruit Unified Sensor | Adafruit | DHT 라이브러리 의존성 |
| U8g2 | oliver (olikraus) | OLED 출력 |

라이브러리 매니저에서 검색이 안 되면 GitHub에서 ZIP으로 받아 `스케치 → 라이브러리 포함하기 → .ZIP 라이브러리 추가`로 설치한다.

- https://github.com/adafruit/DHT-sensor-library
- https://github.com/adafruit/Adafruit_Sensor
- https://github.com/olikraus/u8g2

---

## 6. 동작 설명

| 항목 | 주기 | 내용 |
|---|---|---|
| 신호등 LED | 0.5초 (`LED_INTERVAL`) | 빨강 → 노랑 → 초록 순서로 하나씩 점등 |
| 온습도 측정 | 2초 (`SENSOR_INTERVAL`) | DHT22 측정 후 OLED와 시리얼에 출력 |

- `delay()` 대신 **`millis()` 기반 논블로킹 구조**를 쓴다. 그래서 센서 측정 간격(2초)과 LED 전환 간격(0.5초)이 서로 방해하지 않는다.
- OLED의 "온도", "습도" 글자는 **16×16 한글 비트맵**(XBM)으로 넣었다. U8g2의 한글 폰트는 레오나르도의 플래시(32KB)에 들어가기엔 너무 크기 때문이다.

### OLED 화면

```
┌────────────────────────┐
│ 온도   23.0 °C         │
│                        │
│ 습도   45 %            │
└────────────────────────┘
```

### 시리얼 모니터 출력 (9600 baud)

```
DHT22 온습도 측정 시작
온도: 23.0 ℃	습도: 45 %
```

