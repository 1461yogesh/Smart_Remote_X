# 📡 Smart Remote X

**An ESP32-Based IoT Universal Infrared (IR) Remote Control System.**

SmartRemote X is an IoT-based universal remote control project designed to simplify the operation of multiple infrared-controlled home appliances through a centralized, smartphone-friendly web dashboard.

The project uses ESP32 microcontrollers, an IR receiver, and an IR transmitter to capture, decode, analyze, store, and retransmit infrared remote-control signals. It aims to replace multiple conventional remotes with one centralized smart control interface for compatible TVs, air conditioners, DTH set-top boxes, fans, and soundbars.

<p align="left">
  <img src="https://img.shields.io/badge/Platform-ESP32-222222?logo=espressif&logoColor=white" alt="Platform: ESP32" />
  <img src="https://img.shields.io/badge/Language-Arduino%20C%2B%2B-00979D?logo=arduino&logoColor=white" alt="Language: Arduino C++" />
  <img src="https://img.shields.io/badge/Frontend-HTML%20%7C%20CSS%20%7C%20JS-E34F26" alt="Frontend: HTML CSS JavaScript" />
  <img src="https://img.shields.io/badge/Communication-Wi--Fi%20%2B%20IR-blue" alt="Communication: Wi-Fi and IR" />
  <img src="https://img.shields.io/badge/IR%20Receiver-VS1838B-green" alt="IR Receiver: VS1838B" />
  <img src="https://img.shields.io/badge/Protocol-NEC-orange" alt="IR Protocol: NEC" />
</p>

---

## ✨ Overview

In a typical home, different appliances require different infrared remote controls. Managing multiple remotes can be inconvenient, especially when several devices need to be operated regularly.

SmartRemote X addresses this problem by introducing a centralized infrared control system.

The project consists of two main hardware nodes:

- **IR Receiver Node:** Captures signals from existing appliance remotes and decodes their infrared data, including protocol, address, command, bit length, and raw data where supported.
- **IR Transmitter Node:** Receives control commands through the ESP32-based system and transmits the corresponding infrared signals to compatible appliances.

A web-based dashboard provides a convenient interface for selecting appliances and sending commands.

> **Project Concept:** Capture the original remote signal, decode its information, store the required IR codes, and reproduce the signal using an ESP32-powered infrared transmitter.

## 🚀 Features

- 📱 **Web-Based Control Dashboard** – Operate supported appliances through a centralized browser-based interface.
- 📡 **IR Signal Reception** – Capture infrared signals from original appliance remotes using a VS1838B receiver.
- 🔍 **Protocol Detection** – Identify supported infrared protocols, including NEC.
- 🔢 **Hexadecimal Decoding** – Extract infrared address and command values in hexadecimal format.
- 📊 **Raw Signal Information** – Display raw infrared data and timing information when available.
- 📤 **IR Signal Transmission** – Reproduce stored infrared commands through an IR LED connected to an ESP32.
- 📺 **Multiple Appliance Categories** – Organize controls for TV, AC, DTH, Fan, and Soundbar.
- 🏷️ **Brand and Model Configuration** – Organize supported appliance codes by manufacturer and model.
- 🧩 **Custom IR Code Integration** – Add compatible remote codes to expand appliance support.
- 📶 **Wi-Fi Communication** – Connect the control dashboard with the ESP32-based system.
- 🔧 **Modular Hardware Architecture** – Separate receiver and transmitter nodes for signal analysis and appliance control.
- 📚 **Engineering Documentation** – Include circuit diagrams, hardware photographs, and project demonstration resources.

## 🏗️ System Architecture

SmartRemote X follows a two-node infrared communication architecture.

### 1. IR Receiver Node

The receiver node is responsible for collecting infrared signals from existing remote controls.

**Main components:**
- ESP32 development board.
- VS1838B IR receiver module.
- Breadboard and jumper wires.
- USB power supply.

**Working:**

1. An original appliance remote transmits an infrared signal.
2. The VS1838B receiver detects the incoming infrared signal.
3. The ESP32 processes the received signal using an IR decoding library.
4. The decoder identifies the supported protocol and extracts available information.
5. The Serial Monitor displays the decoded information, including hexadecimal address and command values.

### 2. IR Transmitter Node

The transmitter node reproduces infrared commands to operate compatible appliances.

**Main components:**
- ESP32 development board.
- Infrared LED.
- Current-limiting resistor.
- Required connecting wires and power supply.

**Working:**

1. A user selects an appliance and presses a button on the dashboard.
2. The corresponding command is processed by the control system.
3. The ESP32 identifies the stored infrared protocol, address, and command.
4. The IR transmitter generates the corresponding infrared signal.
5. The target appliance receives and processes the signal if it is compatible with the transmitted code.

## 🔄 System Workflow

```text
       Original Appliance Remote
                  |
                  v
          IR Receiver (VS1838B)
                  |
                  v
             ESP32 Node
                  |
                  v
          IR Signal Decoding
                  |
                  v
       Protocol / Address / Command
                  |
                  v
          IR Code Configuration
                  |
                  v
          SmartRemote X Database
                  |
                  v
       Smartphone Web Dashboard
                  |
                  v
            ESP32 Transmitter
                  |
                  v
             IR LED Output
                  |
                  v
          Target Home Appliance
```

The receiver and transmitter nodes have separate responsibilities. The receiver is used for learning and analyzing remote-control signals, while the transmitter is used for reproducing configured commands.

## 🧠 Understanding Infrared Communication

Infrared remote controls communicate using modulated infrared light. A compatible receiver detects the incoming signal and converts it into an electrical output that can be processed by a microcontroller.

Three important pieces of information are commonly used in decoded IR commands:

### 1. Protocol

The protocol defines the communication format and timing rules used to represent and decode the infrared data.

Examples:
- NEC
- RC5
- RC6
- Sony SIRC
- Samsung
- Panasonic

The actual protocol support depends on the IR decoding and transmission library and the target device.

### 2. Address

The address identifies the intended device or device group within a particular protocol.

It helps distinguish commands intended for different devices, depending on the protocol's addressing mechanism.

### 3. Command

The command identifies the requested operation, such as:

- POWER
- VOL_UP
- VOL_DOWN
- MUTE
- CH_UP
- CH_DOWN
- MENU
- OK

**Example of a decoded NEC signal:**

| Parameter | Example Value |
|---|---|
| Protocol | NEC |
| Address | `0x40` |
| Command | `0x09` |
| Bit Length | 32 |
| Raw Data | `0xF609BF40` |

The above values are an example of captured remote data from the project's testing process. Actual values depend on the remote and button pressed.

### NEC Protocol

NEC is one of the commonly used infrared remote-control protocols.

It uses a defined pulse-distance encoding format and typically transmits a 32-bit data frame containing address and command information, with complementary fields in the standard format.

For a basic NEC transmission, the Arduino IRremote-style API can be used:

```cpp
IrSender.sendNEC(0x40, 0x09, 0);
```

Here:

- `0x40` represents the address.
- `0x09` represents the command.
- `0` represents the number of additional repeat transmissions.

The exact API and parameters depend on the installed IR library.

> Not every appliance uses NEC. Some air conditioners and other appliances use different protocols or longer state-based infrared messages. Their complete data format must be captured and reproduced appropriately.

## 🧰 Hardware Components

| Component | Purpose |
|---|---|
| ESP32 Development Board | Main microcontroller for receiver and transmitter nodes |
| VS1838B IR Receiver | Detects incoming infrared remote signals |
| IR LED | Transmits infrared commands to appliances |
| Resistor | Limits current through the IR LED |
| Breadboard | Prototype circuit assembly |
| Jumper Wires | Hardware connections |
| USB Power Supply | Powers the ESP32 development boards |
| Existing Appliance Remotes | Sources of original infrared commands |

The exact component arrangement and pin connections may vary between receiver and transmitter implementations.

## 💻 Software and Technology Stack

### Hardware Programming
- Arduino IDE
- Arduino C++
- ESP32 Board Support Package
- Compatible infrared decoding and transmission library

### Web Development
- HTML5 – Dashboard structure.
- CSS3 – User interface and responsive styling.
- JavaScript – Dashboard interactions and command handling.

### Communication Technologies
- Wi-Fi – Communication between the web interface and the ESP32 control system.
- Infrared Communication – Wireless command transmission to compatible appliances.

### Development Tools
- Arduino IDE
- Serial Monitor
- Web Browser
- Git and GitHub

## ⚙️ Appliance Categories

SmartRemote X organizes appliance controls into different categories.

| Category | Purpose |
|---|---|
| TV | Television power, volume, channels, navigation, and other supported functions |
| AC | Air-conditioner control using compatible infrared commands |
| DTH | Set-top box power, navigation, channel, and menu controls |
| Fan | Compatible infrared fan controls |
| Soundbar | Power, volume, mute, and other supported audio commands |

### Custom Model Support

The system is designed to accommodate additional appliance brands and models by integrating their corresponding infrared command information.

For a new device:

1. Obtain its original remote.
2. Capture the infrared signals using the receiver node.
3. Identify the protocol and decoded data.
4. Verify the address and command values.
5. Configure the corresponding device commands in the firmware.
6. Test the transmitted commands against the actual appliance.

Commands that have not yet been captured and verified should not be treated as confirmed working codes.

## 🧪 Signal Capture and Decoding

The receiver node provides a way to inspect original remote-control signals.

A typical decoded output may look like this:

```text
========================
IR Signal Received

Protocol: NEC
Address: 0x40
Command: 0x09
Bits: 32

Send with:
IrSender.sendNEC(0x40, 0x09, 0);

========================
```

The Serial Monitor helps identify the correct hexadecimal values needed when configuring new appliance commands.

For repeat frames, the decoder may report a repeat indication rather than a complete new data frame. These should be interpreted according to the selected protocol.

## 📸 Project Gallery

The following directories can be used to organize actual hardware photographs, dashboard screenshots, and circuit diagrams.

```text
assets/
├── hardware/
│   ├── transmitter.webp
│   ├── transmitter-angle.webp
│   ├── transmitter-wiring.webp
│   ├── receiver.webp
│   ├── receiver-angle.webp
│   └── receiver-wiring.webp
│
├── dashboard/
│   ├── dashboard-home.png
│   ├── tv-control.png
│   ├── ac-control.png
│   └── appliance-selection.png
│
├── circuits/
│   ├── transmitter-circuit.svg
│   └── receiver-circuit.svg
│
└── video/
    └── smartremote-explainer.mp4
```

Add images to the repository and display them in this section using their actual repository paths.

## 🔧 Getting Started

### 1. Prepare the Hardware

- Assemble the receiver node using an ESP32 and VS1838B receiver.
- Assemble the transmitter node using an ESP32, IR LED, and suitable resistor.
- Verify the connections and power requirements.
- Check that the receiver and transmitter circuits are functioning correctly.

### 2. Prepare the Arduino Environment

1. Install Arduino IDE.
2. Install ESP32 board support.
3. Install the IR library used by the project firmware.
4. Select the appropriate ESP32 board.
5. Select the correct serial port.

### 3. Configure the IR Receiver

1. Upload the receiver firmware.
2. Open Serial Monitor.
3. Point an original remote toward the receiver.
4. Press different remote buttons.
5. Record the detected protocol, address, command, and raw data where available.

### 4. Configure the Transmitter

1. Open the transmitter firmware.
2. Configure the supported appliance command table.
3. Enter verified protocol, address, and command values.
4. Verify the IR LED circuit.
5. Upload the firmware to the ESP32.

### 5. Access the Dashboard

1. Configure the Wi-Fi settings required by the project.
2. Upload the appropriate ESP32 firmware.
3. Connect the phone or computer to the required network.
4. Open the project dashboard.
5. Select an appliance and test its supported commands.

The exact firmware filenames, GPIO assignments, library versions, network configuration, and dashboard connection method depend on the actual implementation in the repository.

> Never publish Wi-Fi passwords, private credentials, or sensitive configuration values in a public repository.

## 🧪 Testing Checklist

- [ ] ESP32 receiver node powers on correctly.
- [ ] VS1838B detects infrared signals.
- [ ] Supported protocols are decoded correctly.
- [ ] Hexadecimal addresses and commands are displayed.
- [ ] Repeat frames are handled appropriately.
- [ ] Transmitter node generates infrared signals.
- [ ] IR LED output is verified.
- [ ] Dashboard loads correctly.
- [ ] Wi-Fi communication works as configured.
- [ ] Supported appliance commands are tested individually.
- [ ] Custom appliance codes are verified before integration.
- [ ] Receiver and transmitter circuit connections are checked.

## 🔮 Future Scope

SmartRemote X has several opportunities for further development:

- **Expanded IR Code Database:** Add verified codes for more appliance brands and models.
- **Broader Protocol Support:** Integrate additional infrared protocols beyond NEC.
- **Improved Transmission Range:** Optimize the IR LED driver circuit and transmitter placement.
- **Multiple Transmitter Units:** Use additional IR transmitters to cover different rooms or directions.
- **Smartphone Experience:** Improve the dashboard and mobile control experience.
- **Appliance Auto-Configuration:** Develop a learning workflow for capturing and saving remote commands.
- **Voice Assistant Integration:** Explore voice-based appliance control.
- **Smart Home Integration:** Connect the project with other home automation platforms.
- **Custom IR Learning:** Build a more advanced system for capturing and managing complete IR command data.

## 🛡️ Safety and Security

- Use a suitable current-limiting resistor for the IR LED.
- Verify ESP32 GPIO voltage and current limitations.
- Use an appropriate driver circuit if the IR LED requires more current than a GPIO can safely supply.
- Avoid short circuits and incorrect power connections.
- Do not expose the dashboard publicly without appropriate authentication and security controls.
- Keep Wi-Fi credentials and other secrets out of public source code.
- Test infrared commands with compatible appliances and verify their behavior.

## 📂 Project Structure

A suggested repository structure is:

```text
SmartRemote-X/
│
├── README.md
│
├── receiver/
│   └── receiver.ino
│
├── transmitter/
│   └── transmitter.ino
│
├── dashboard/
│   ├── index.html
│   ├── style.css
│   └── script.js
│
├── circuits/
│   ├── receiver-circuit.html
│   └── transmitter-circuit.html
│
├── assets/
│   ├── hardware/
│   ├── dashboard/
│   ├── circuits/
│   └── video/
│
└── docs/
    └── project-documentation.md
```

This is a suggested organizational structure. Adapt the paths and filenames to match the actual uploaded project files.

## 👨‍💻 Author

**Yogesh Kumar**

GitHub: [@1461yogesh](https://github.com/1461yogesh)

Interested in IoT, Embedded Systems, Electronics, Python, C, and practical engineering applications.

## 📄 License

Choose and add an appropriate `LICENSE` file if you want others to reuse, modify, or distribute this project.

Until a license is added, reuse and redistribution are not automatically permitted.

---

<p align="center">

**SmartRemote X**

*One Smartphone. Multiple Appliances. One Smart Remote.*

Built with ESP32, Infrared Communication, and IoT.

</p>
