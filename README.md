# Wi-Fi Controlled RC Car (ESP32 + L298N)

A Wi-Fi-controlled robotic car built on the **ESP32 Dev Module** and **L298N Dual H-Bridge Motor Driver**, originally developed for a college-level robotics competition. The ESP32 hosts a lightweight HTTP web server on Port 80 that serves a responsive smartphone control interface, allowing real-time directional driving over local Wi-Fi without needing a dedicated mobile app installation.

## Features
- **Embedded HTTP Web Controller:** Hosts a mobile-friendly HTML/JavaScript control panel directly on the ESP32 (`/`), issuing non-blocking `fetch('/move?dir=...')` requests.
- **5-State Directional Control:** Supports **Forward (`F`)**, **Backward (`B`)**, **Left (`L`)**, **Right (`R`)**, and **Stop (`S`)** using differential drive logic across two motor channels.
- **Safe Startup Initialization:** Drives all motor control pins (`IN1`–`IN4`) `LOW` via `stopCar()` during `setup()` before enabling `ENA` and `ENB`, preventing unintended movement at power-on.
- **Zero External Libraries Required:** Uses only built-in ESP32 Arduino Core libraries (`WiFi.h` and `WebServer.h`).
- **Credential Isolation:** Keeps Wi-Fi SSID and password in a git-ignored `firmware/secrets.h` header.

## Circuit Diagram

![ESP32 Wi-Fi RC Car Circuit Diagram](docs/circuit-diagram.png)

## Hardware & GPIO Pinout

| L298N Motor Driver Pin | ESP32 Dev Module Pin | Function |
| :--- | :--- | :--- |
| `ENA` | `GPIO 22` | Enable Motor Channel A (Left) |
| `IN1` | `GPIO 16` | Motor Channel A Input 1 |
| `IN2` | `GPIO 17` | Motor Channel A Input 2 |
| `ENB` | `GPIO 23` | Enable Motor Channel B (Right) |
| `IN3` | `GPIO 18` | Motor Channel B Input 3 |
| `IN4` | `GPIO 19` | Motor Channel B Input 4 |
| `12V` (VCC) | Battery `+` (7.4V–12V) | Motor Power Supply |
| `GND` | Battery `-` & ESP32 `GND` | Common Ground (Required) |
| `5V` (Output) | ESP32 `VIN` (5V) | Regulated 5V Power for ESP32 (with 5V jumper ON) |
| `OUT1` / `OUT2` | Left DC Motor(s) | Channel A Motor Output |
| `OUT3` / `OUT4` | Right DC Motor(s) | Channel B Motor Output |

## Motor Direction Logic

| Command (`dir`) | Action | `IN1` | `IN2` | `IN3` | `IN4` |
| :--- | :--- | :---: | :---: | :---: | :---: |
| `F` | Forward | `HIGH` | `LOW` | `HIGH` | `LOW` |
| `B` | Backward | `LOW` | `HIGH` | `LOW` | `HIGH` |
| `L` | Pivot Left | `LOW` | `HIGH` | `HIGH` | `LOW` |
| `R` | Pivot Right | `HIGH` | `LOW` | `LOW` | `HIGH` |
| `S` | Stop | `LOW` | `LOW` | `LOW` | `LOW` |

## Repository Structure

```text
wifi-controlled-rc-car/
├── firmware/
│   ├── firmware.ino          # Main ESP32 HTTP WebServer & L298N motor control sketch
│   └── secrets.example.h     # Template for Wi-Fi SSID and password
├── docs/
│   └── circuit-diagram.png   # Complete ESP32 + L298N + DC Motors wiring diagram
├── .gitignore                # Excludes firmware/secrets.h and build artifacts
├── LICENSE                   # MIT License
└── README.md                 # Project documentation, pinout & setup guide
```

## IDE & Library Setup (Arduino IDE)

1. **Install Arduino IDE (2.x):** Download from [arduino.cc](https://www.arduino.cc/en/software).
2. **Add ESP32 Board Manager URL:**
   - Go to **File → Preferences → Additional Boards Manager URLs** and add:
     `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. **Install ESP32 Board Package:**
   - Open **Tools → Board → Boards Manager**, search for **esp32** (by Espressif Systems), and click **Install**.
4. **Required Libraries (Built-in with ESP32 Board Package):**
   - `WiFi.h`
   - `WebServer.h`

## Installation & Usage

1. **Clone the Repository**
   ```bash
   git clone https://github.com/arpanpachal755-lab/wifi-controlled-rc-car.git
   cd wifi-controlled-rc-car
   ```

2. **Configure Wi-Fi Credentials**
   ```bash
   cp firmware/secrets.example.h firmware/secrets.h
   ```
   Open `firmware/secrets.h` and set your `WIFI_SSID` and `WIFI_PASS`.

3. **Flash the Firmware**
   - Open `firmware/firmware.ino` in **Arduino IDE**.
   - Select **Board:** `ESP32 Dev Module` and your active COM **Port**.
   - Click **Upload** and open the **Serial Monitor** at `115200` baud.

4. **Drive the Car**
   - Once connected to Wi-Fi, note the IP address printed in the Serial Monitor (e.g., `http://192.168.1.42`).
   - Connect your smartphone to the **same Wi-Fi network**, open that IP address in your browser, and use the on-screen controls (`Forward`, `Left`, `Stop`, `Right`, `Backward`).

## Future Scope
- Implement **joystick-based control** (using WebSockets + PWM speed control on `ENA`/`ENB`) for smoother, proportional steering and improved real-time maneuverability.

## License
Distributed under the MIT License. See `LICENSE` for more information.
