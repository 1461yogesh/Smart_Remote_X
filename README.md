![Smart Remote X project banner](assets/project-banner.svg)

<div align="center">
  <h1>📡 Smart Remote X</h1>
  <p><strong>An ESP32-based IoT universal infrared (IR) remote control system with a smartphone-friendly web dashboard.</strong></p>
  <p>
    <img src="https://img.shields.io/badge/Platform-ESP32-222222?style=for-the-badge&logo=espressif&logoColor=white" alt="ESP32" />
    <img src="https://img.shields.io/badge/Language-Arduino%20C%2B%2B-00979D?style=for-the-badge&logo=arduino&logoColor=white" alt="Arduino C++" />
    <img src="https://img.shields.io/badge/Frontend-HTML%20%7C%20CSS%20%7C%20JavaScript-E34F26?style=for-the-badge" alt="HTML CSS JavaScript" />
  </p>
</div>

---

## About the project

**Smart Remote X** is an IoT-based universal infrared remote control project designed to operate multiple home appliances through one centralized, smartphone-friendly web dashboard. Using ESP32 microcontrollers, a VS1838B IR receiver, and an IR transmitter LED, it captures, decodes, stores, and retransmits infrared signals for compatible TVs, air conditioners, DTH set-top boxes, fans, and soundbars.

## Features and modules

| Module | Purpose |
|---|---|
| Web control dashboard | Operate supported appliances from a centralized browser interface |
| IR receiver node | Capture original remote signals with a VS1838B sensor and decode protocol, hex address, command, and raw data |
| IR transmitter node | Reproduce stored infrared commands (including NEC) through an IR LED |
| Appliance categories | Organize controls for TV, AC, DTH, Fan, and Soundbar |
| Brand and model configuration | Structure supported appliance codes by manufacturer and model |
| Custom IR code integration | Add newly captured and verified remote codes to expand support |
| Wi-Fi communication | Connect the web dashboard with the ESP32 transmitter node |

## Technology stack and hardware

| Component / Technology | Role |
|---|---|
| ESP32 Development Board | Main microcontroller for receiver and transmitter nodes |
| VS1838B IR Receiver | Detects incoming infrared remote signals |
| IR LED + Resistor | Transmits infrared commands safely to target appliances |
| Arduino IDE & Arduino C++ | ESP32 firmware and IR decoding/transmission |
| HTML5, CSS3, JavaScript | Responsive web control dashboard |
| Wi-Fi & IR (NEC and others) | Wireless command routing and appliance signaling |

## Architecture

```text
Original Appliance Remote
      │
      ▼
IR Receiver (VS1838B) ──► ESP32 Receiver Node ──► Protocol / Address / Command
                                                          │
                                                          ▼
Smartphone Web Dashboard ──► Wi-Fi ──► ESP32 Transmitter Node ──► IR LED ──► Target Appliance
```

**Example decoded NEC signal:**

| Parameter | Example value |
|---|---|
| Protocol | NEC |
| Address | `0x40` |
| Command | `0x09` |
| Bit length | 32 |
| Raw data | `0xF609BF40` |

## Project structure

```text
Smart_Remote_X/
├── receiver/
│   └── receiver.ino          # IR signal capture & decoding
├── transmitter/
│   └── transmitter.ino       # Wi-Fi command handler & IR transmission
├── dashboard/
│   ├── index.html
│   ├── style.css
│   └── script.js
├── circuits/                 # Receiver & transmitter circuit diagrams
├── assets/                   # Hardware photos, dashboard screenshots & video
└── docs/                     # Project documentation
```

## Run locally

### 1. Prepare hardware and Arduino IDE

1. Assemble the receiver node (ESP32 + VS1838B) and transmitter node (ESP32 + IR LED + current-limiting resistor).
2. Install **Arduino IDE**, the **ESP32 Board Support Package**, and the required IR library.

### 2. Capture and decode IR codes

1. Upload the receiver firmware and open **Serial Monitor**.
2. Point an original remote at the VS1838B receiver and press buttons.
3. Record the detected protocol, hexadecimal address, command, and raw data.

### 3. Configure transmitter and open dashboard

1. Add verified appliance codes and your Wi-Fi settings to the transmitter firmware.
2. Upload to the transmitter ESP32.
3. Connect your phone or computer to the same network, open the dashboard, and test supported commands.

## Safety and security

- Use a suitable current-limiting resistor or driver circuit for the IR LED.
- Verify ESP32 GPIO voltage and current limits before wiring.
- Keep Wi-Fi passwords and private credentials out of public source code.
- Do not expose the local control dashboard publicly without authentication.

## Developer and license

**Developer:** [Yogesh Kumar](https://github.com/1461yogesh)  
**Repository:** [1461yogesh/Smart_Remote_X](https://github.com/1461yogesh/Smart_Remote_X)  
**License:** Add a `LICENSE` file if you want to define permissions for reuse and redistribution.

---

<div align="center">
  <strong>Smart Remote X — One Smartphone. Multiple Appliances. One Smart Remote.</strong>
  <p><sub>Built with ESP32, Infrared Communication, and IoT.</sub></p>
</div>