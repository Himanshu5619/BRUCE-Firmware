# 🛡️ BRUCE Firmware — ESP32 Hardware Security & Diagnostics Suite

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Platform: ESP32](https://img.shields.io/badge/Platform-ESP32-red.svg)](https://www.espressif.com/)
[![Framework: Arduino / PlatformIO](https://img.shields.io/badge/Framework-Arduino%20%7C%20PlatformIO-green.svg)](https://platformio.org/)

**BRUCE Firmware** is a modular embedded security evaluation and RF diagnostics firmware engineered for the **ESP32** microcontroller family (including ESP32 DevKit v1, NodeMCU, M5Stack Core, and Cardputer).

It provides low-level hardware access to inspect 2.4GHz Wi-Fi frame distributions, survey IEEE 802.11 security postures, analyze Bluetooth Low Energy (BLE) peripheral beacons, and audit embedded hardware vulnerabilities.

---

## ⚡ Key Capabilities

- **IEEE 802.11 AP Survey**: Active and passive scanning of wireless access points, extracting SSID, BSSID, RSSI signal levels, and authentication standards (WEP, WPA, WPA2, WPA3).
- **Promiscuous Packet Telemetry**: Real-time packet throughput monitoring across channels 1–14 without association or authentication.
- **BLE Peripheral Analysis**: Active background scanning of Bluetooth Low Energy advertisements, signal attenuation tracking, and Service UUID enumeration.
- **Cross-Platform Compatibility**: Fully deployable to standard ESP32 NodeMCU, ESP32-WROOM, and M5Stack display devices.
- **Interactive Serial Diagnostic Shell**: Command-line diagnostic interface operating over USB UART at 115200 baud.

---

## 📁 Repository Structure

```
BRUCE-Firmware/
├── platformio.ini         # PlatformIO build configuration & board definitions
├── include/
│   ├── config.h          # Hardware pinouts, banner, and system constants
│   ├── wifi_audit.h      # 802.11 wireless diagnostics interface
│   └── ble_audit.h       # Bluetooth Low Energy scanner definitions
├── src/
│   ├── main.cpp          # Firmware lifecycle and interactive serial shell
│   ├── wifi_audit.cpp    # 802.11 scan and promiscuous frame inspection
│   └── ble_audit.cpp     # BLE discovery and payload inspection
└── README.md             # Architecture documentation
```

---

## 🛠️ Build & Flashing Instructions

### Option 1: Using PlatformIO (Recommended)

1. Clone the repository:
   ```bash
   git clone https://github.com/Himanshu5619/BRUCE-Firmware.git
   cd BRUCE-Firmware
   ```

2. Connect your ESP32 board via USB.

3. Build and upload firmware:
   ```bash
   pio run --target upload
   ```

4. Open the interactive serial monitor:
   ```bash
   pio device monitor -b 115200
   ```

### Option 2: Using Arduino IDE

1. Install the **ESP32 by Espressif Systems** board package in the Arduino Boards Manager.
2. Open `src/main.cpp` (or configure as an `.ino` sketch) and include the files in your project directory.
3. Select board: `ESP32 Dev Module`.
4. Upload at `115200` baud.

---

## 💻 Interactive Shell Commands

Once flashed, connect via serial terminal at `115200` baud:

```
  ____  ____  _   _  ____ _____ 
 | __ )|  _ \| | | |/ ___| ____|
 |  _ \| |_) | | | | |   |  _|  
 | |_) |  _ <| |_| | |___| |___ 
 |____/|_| \_\\___/ \____|_____|
  ESP32 Hardware Security Suite

Available Diagnostics Commands:
  1 - Scan 802.11 Wireless Access Points
  2 - Run Channel Monitor on Channel 6 (5s)
  3 - Scan Bluetooth Low Energy (BLE) Peripherals (5s)
  h - Print this help menu
```

---

## ⚖️ Legal & Ethical Notice

This software is developed strictly for **authorized educational, diagnostic, and security auditing purposes**. It must only be used on hardware and networks that you own or have explicit written permission to assess.
