# Arduino Leonardo: GP2Y1010AU0F 미세먼지 센서 + 1602 I2C LCD

Sharp GP2Y1010AU0F 센서로 먼지 농도(µg/m³)를 측정해서 1602 I2C LCD에 **농도, 센서 전압, 등급**을 표시한다. 같은 측정값을 시리얼 모니터로도 출력한다.

<p align="center">
<img width="50%" alt="KakaoTalk_20261228_134431203" src="https://github.com/user-attachments/assets/d96ca18d-f865-4633-bc35-a39c54ac4673" />
</p>


![board](https://img.shields.io/badge/board-Arduino%20Leonardo-00979D) ![sensor](https://img.shields.io/badge/sensor-GP2Y1010AU0F-blue) ![display](https://img.shields.io/badge/display-LCD%201602%20I2C-lightgrey)

---

## 1. 폴더 구조

```
.
├── readme.md
├── wiring.svg                       # 배선도
└── GP2Y1010_LCD_Leonardo/
    └── GP2Y1010_LCD_Leonardo.ino     # 메인 스케치
```

> Arduino IDE는 `.ino` 파일 이름과 폴더 이름이 같아야 열 수 있다.

---

## 2. 부품 목록

| 부품 | 사양 | 비고 |
|---|---|---|
| Arduino Leonardo | ATmega32U4 | **I2C가 D2(SDA), D3(SCL)** |
| Sharp GP2Y1010AU0F | 광학식 먼지 센서, 6핀 커넥터 | 아날로그 출력 |
| QAPASS 1602 LCD | 16×2, I2C 백팩 | 주소 **0x27** |
| 저항 | 150Ω | 센서 LED 전류 제한 |
| 전해 커패시터 | 220µF | 센서 LED 전원 안정화, **극성 주의** |
| 브레드보드, 점퍼선 | | |

---

## 3. 핀 맵 (한눈에 보기)

| 레오나르도 핀 | 연결 대상 | 용도 |
|---|---|---|
| **D2** | LCD `SDA` | I2C 데이터 |
| **D3** | LCD `SCL` | I2C 클럭 |
| **D7** | 센서 3번 `LED` | 센서 내부 LED 제어 |
| **A0** | 센서 5번 `Vo` | 아날로그 출력 읽기 |
| **5V** | 센서 6번 `Vcc`, LCD `VCC`, 150Ω 저항 | 전원 |
| **GND** | 센서 2번·4번, LCD `GND`, 커패시터 − | 공통 GND |

> 레오나르도는 D2가 I2C SDA라서 LCD와 겹친다. 그래서 센서 LED 제어 핀을 D2 대신 **D7**에 연결한다.

---

## 4. 배선 상세

![배선도](./wiring.svg)

### 4-1. GP2Y1010AU0F

| 센서 핀 | 연결 |
|---|---|
| 1 V-LED | 150Ω 저항을 거쳐 5V, 220µF 커패시터의 **+** |
| 2 LED-GND | GND |
| 3 LED | **D7** |
| 4 S-GND | GND |
| 5 Vo | **A0** |
| 6 Vcc | 5V |

```
5V ───[ 150Ω ]───┬─── 센서 1번 (V-LED)
                 │ +
               [220µF]
                 │ −
GND ─────────────┘
```

### 4-2. 1602 I2C LCD

| LCD 핀 | 레오나르도 |
|---|---|
| GND | GND |
| VCC | 5V |
| SDA | **D2** |
| SCL | **D3** |

---

## 5. 필요한 라이브러리

Arduino IDE의 **라이브러리 매니저**(`Ctrl+Shift+I`)에서 설치한다.

| 라이브러리 | 제작자 | 용도 |
|---|---|---|
| LiquidCrystal I2C | Frank de Brabander | LCD 출력 |

`Wire`는 Arduino IDE에 기본으로 포함되어 있다.

---

## 6. 동작 설명

### 측정 과정

1. D7을 `LOW`로 내려 센서 내부 LED를 켠다. (`LOW`일 때 켜짐)
2. 280µs 뒤 A0에서 출력 전압을 읽고 LED를 끈다.
3. 약 10ms 간격으로 20번(`SAMPLES`) 반복해서 평균을 낸다.
4. 평균 전압을 농도로 환산해 LCD와 시리얼에 출력한다.

측정에 약 0.2초, 대기에 0.8초가 걸려 화면은 **약 1초마다** 갱신된다.

### 농도 계산

```
먼지 농도(µg/m³) = (측정 전압 − 기준 전압) / 0.005
```

- `SENSITIVITY` = 0.005: 1µg/m³당 전압 변화(V), 데이터시트의 대표값이다.
- `vClean`: 깨끗한 공기에서의 기준 전압. 0.60V에서 시작하고, 더 낮은 전압이 측정되면 그 값으로 **자동 보정**된다.
- 기준 전압은 내려가기만 하고 다시 올라가지 않는다. 리셋하면 0.60V로 돌아간다.

### 등급 기준

| 농도 (µg/m³) | 표시 |
|---|---|
| 30 이하 | `GOOD` |
| 80 이하 | `NORMAL` |
| 150 이하 | `BAD` |
| 150 초과 | `V.BAD` |

> 이 센서는 PM10과 PM2.5를 구분하지 못하고, 환산에도 대표값을 쓴다. 농도와 등급은 **참고용**으로만 본다.

### LCD 화면 (예시)

```
┌────────────────┐
│Dust:50 ug/m3   │
│0.85V NORMAL    │
└────────────────┘
```

### 시리얼 모니터 출력 (9600 baud, 예시)

```
Vo: 0.850 V  | baseline: 0.600 V  | dust: 50.0 ug/m3
```
