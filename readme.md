# Electronic Code Lock (Serrure codée)


**Author:**
- Marnissi Ahmed Mustapha
---

## Overview

This project implements an electronic 4-digit code lock on an **STM32 NUCLEO-L476RG** development board using the **Arduino framework** under **PlatformIO**.

Following **Variant 1** of the lab specification, the system combines:
- A **16×2 parallel LCD** (HD44780, 4-bit mode) to guide the user
- A **4×4 matrix keypad** connected over **I2C** via a **PCF8574** I/O expander (`0x20`)
- A **relay module** controlling the lock actuator

Three software architectures are included in the repository: a standalone `loop()` implementation, a timer-driven **sEOS** finite-state machine, and a cooperative **SCH** multi-tasking scheduler (active in `project/src/main.cpp`).

![Hardware Setup — NUCLEO-L476RG, 16x2 LCD displaying "Code correcte", 4x4 keypad with PCF8574, and relay module](images/image.jpeg)

---

## Features

- Displays `"Entrer le code :"` on startup
- Masks each entered key with `*` on the LCD
- Supports single-digit correction/backspace using the `C` key
- Automatically clears partial input after **7 seconds** of inactivity
- Verifies the 4-digit code against the predefined password (`1257`):
  - **Correct code:** displays `"Code correcte"` and activates the relay (`D8` HIGH) for ~3 seconds
  - **Incorrect code:** displays `"Code errone"` for ~3 seconds while keeping the relay inactive
- Automatically resets and prompts for a new code after 3 seconds

---

## Hardware & Wiring

### Components
| Component | Role | Details |
| :--- | :--- | :--- |
| **NUCLEO-L476RG** | Main MCU board | STM32L476RG, 3.3 V logic, Arduino framework |
| **16×2 LCD** | User display | HD44780 controller, 4-bit parallel mode (5 V supply) |
| **4×4 Matrix Keypad** | Code input | Keys `0`–`9` and `A`–`F` |
| **PCF8574** | I2C I/O expander | I2C address `0x20` |
| **Relay Module** | Lock actuator | Digital output control |
| **Potentiometer** | LCD contrast | Connected to LCD `VO` pin |

### Pinout Connections
| Peripheral | Signal | NUCLEO-L476RG Pin |
| :--- | :--- | :--- |
| **LCD 16×2** | `RS` | `D2` |
| **LCD 16×2** | `E` (Enable) | `D3` |
| **LCD 16×2** | `D4` / `D5` / `D6` / `D7` | `D4` / `D5` / `D6` / `D7` |
| **Relay** | Control (`IN`) | `D8` |
| **PCF8574** | `SDA` / `SCL` (I2C) | Board I2C pins (`Wire`) |
| **Keypad (via PCF8574)** | Rows `P0`–`P3`, Cols `P4`–`P7` | I2C Address `0x20` |

---

## Project Structure

```text
Tic3/
├── readme.md
├── images/
│   └── image.jpeg            # Hardware setup photo
└── project/
    ├── platformio.ini          # PlatformIO config (nucleo_l476rg, dependencies)
    ├── src/
    │   └── main.cpp            # Final cooperative scheduler (SCH) implementation
    ├── lib/
    │   ├── Keypad_I2C/         # I2C keypad driver for PCF8574
    │   ├── sEOS/               # Simple Embedded Operating System (TIM6)
    │   └── SCH/                # Cooperative task scheduler (schSTM32)
    └── test/
        ├── lcd.cpp             # Step 1: LCD display test
        ├── keypad.cpp          # Standalone loop() implementation
        └── sEosTask.cpp        # sEOS state-machine implementation (TIM6 @ 20 Hz)
```

---

## Software Architecture

### 1. Cooperative Scheduler Version (`project/src/main.cpp`)
Uses `schSTM32.h` initialized at **100 Hz** (10 ms tick) with two non-blocking tasks:
- **`Task_Keypad`** (period: `1` tick / 10 ms): polls the I2C keypad, records digits, and prints `*`.
- **`Task_FSM`** (period: `5` ticks / 50 ms): handles the 7 s inactivity timeout, `C` key deletion, 4-digit code comparison, relay control, and a non-blocking 3 s reset timer using a tick counter (`counter > 60`).

### 2. sEOS Version (`project/test/sEosTask.cpp`)
Uses `sEOS_Init` on hardware timer **TIM6** at **20 Hz** (every 50 ms) to run a 4-state FSM (`GET_CODE`, `CHECK_CODE`, `TRUE_RESULT`, `FALSE_RESULT`) with an empty `loop()`.

### 3. Standalone Loop Version (`project/test/keypad.cpp`)
Runs all keypad polling, LCD updates, timeout checks, and relay control sequentially inside `loop()`.

---

## Getting Started

### Prerequisites
- [Visual Studio Code](https://code.visualstudio.com/) with the [PlatformIO IDE](https://platformio.org/platformio-ide) extension (or PlatformIO Core CLI)

### Dependencies (`project/platformio.ini`)
- `arduino-libraries/LiquidCrystal@^1.0.7`
- `chris--a/Keypad@^3.1.1`
- Local libraries in `project/lib/`: `Keypad_I2C`, `Wire`, `sEOS`, `SCH`

### Build & Upload
From the `project/` directory:

```bash
# Build the firmware
pio run

# Upload to the NUCLEO-L476RG board
pio run --target upload

# Open serial monitor (115200 baud)
pio device monitor
```

---

## Known Limitations & Future Improvements

As documented in the lab report:
- **Relay pulse duration:** currently ~3 s (specification target: `500 ms`)
- **Inactivity timeout:** currently `7 s` (specification target: `1 minute`)
- **sEOS blocking delay:** `project/test/sEosTask.cpp` uses `delay(3000)` inside `reset()` during the timer interrupt; the `SCH` version in `project/src/main.cpp` resolves this using a non-blocking tick counter.
