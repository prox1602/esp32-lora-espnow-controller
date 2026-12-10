# ESP32-S3 Dual-Protocol RC Controller (LoRa 2.4 GHz + ESP-NOW)

> **Project Status: Work in Progress (Hardware Rev 1.0 Built / Rev 2.0 Custom PCB & MCP23017 Upgrade Planned)**  
> The Rev 1.0 handheld transmitter prototype has been assembled and wired to validate ergonomics and core firmware. Development is currently transitioning to **Rev 2.0**, replacing the single-sided perfboard with a custom 2-layer KiCad PCB, adding an **MCP23017** I2C GPIO expander, and fixing LoRa pin routing.

<p align="center">
  <img src="assets/proto_board_top.jpg" alt="Custom Perfboard Assembly with E28 LoRa Module" height="260">
  <img src="assets/proto_internal.jpg" alt="Internal Wiring and ESP32-S3 Inside 3D-Printed Enclosure" height="260">
</p>

A custom, programmable handheld RC transmitter built around the **ESP32-S3** to control multiple robotics platforms — including my [ESP32-C3 Mini Quadcopter](https://github.com/prox1602/esp32-c3-mini-quadcopter) and wheeled mobile robot — over both **2.4 GHz LoRa** and **ESP-NOW**.

---

## Key Features & Design Goals

* **Dual Wireless Protocols:** Supports long-range communication via an **EBYTE E28-2G4M20S** (Semtech SX1280/SX1281 2.4 GHz LoRa) module with an external SMA antenna, as well as low-latency peer-to-peer **ESP-NOW** directly from the ESP32-S3.
* **On-Device Channel Configuration:** Equipped with a **0.96" 128×64 I2C OLED display** and an EC11 rotary encoder with push-button, allowing real-time navigation through menus to remap physical controls to logical RC channels, adjust trims/limits, and switch active robot profiles without reflashing.
* **Rich Physical Control Interface:** Combines 2 analog 2-axis thumb joysticks (with integrated buttons), 2 rotary potentiometers, 2 toggle switches, 6 momentary push-buttons, and 1 rotary encoder.
* **Self-Contained Li-Ion Power:** Powered by a single **18650 Li-Ion cell** paired with an integrated USB-C UPS charging and boost converter module and a physical main power toggle switch.

<p align="center">
  <img src="assets/proto_board_bottom.jpg" alt="Point-to-Point Enameled Copper Wire Routing" height="260">
  <img src="assets/proto_lora.jpg" alt="E28-2G4M20S Module and SMA Antenna Feed" height="260">
</p>

---

## Hardware Architecture & Bill of Materials

| Component | Specification | Qty | Role |
| :--- | :--- | :---: | :--- |
| **Microcontroller** | ESP32-S3-WROOM-1 DevKit (Dual USB-C) | 1 | Main controller, UI logic & ESP-NOW radio |
| **LoRa Transceiver** | EBYTE E28-2G4M20S (SX1280/SX1281, 2.4 GHz) | 1 | Long-range telemetry & control link |
| **Antenna** | 2.4 GHz External SMA Antenna + U.FL pigtail | 1 | RF transmission outside the enclosure |
| **Display** | 0.96" OLED Graphic Display (128×64 px, I2C) | 1 | Channel mapping UI, telemetry & status |
| **Primary Sticks** | 2-Axis Analog Thumb Joystick Module (with SW) | 2 | Pitch/Roll & Throttle/Yaw control |
| **Auxiliary Inputs** | Rotary Potentiometers | 2 | Aux proportional channels / gain tuning |
| **Menu Navigation** | EC11 Rotary Encoder with Push-Button | 1 | OLED menu navigation & parameter adjustment |
| **Switches & Buttons** | MTS-102 ON-ON Toggle Switches (`2×`), Momentary Push-Buttons (`6×`) | 8 | Flight modes, arming, macros & digital channels |
| **GPIO Expander *(Rev 2.0)*** | Microchip MCP23017 (16-bit I2C, pin-header socketed) | 1 | Offloads digital switches/buttons from ESP32-S3 |
| **Power Supply** | 1× 18650 Li-Ion Cell + USB-C UPS Boost/Charger Module | 1 | Portable battery management & 5V/3.3V regulation |
| **Enclosure** | Custom 3D-Printed Handheld Case & Mounts | 1 set | Ergonomic housing, battery & joystick mounts |

---

## Hardware Iterations & Lessons Learned

### Rev 1.0 — Hand-Wired Perfboard Prototype (Current Snapshot)
To validate pinouts, ergonomics, and firmware quickly before fabricating a PCB, Rev 1.0 was built on a custom-cut **single-sided phenolic perfboard** acting as a breakout hub between the ESP32-S3, the E28 LoRa module, and pin headers for all front-panel controls, routed point-to-point using **enameled copper magnet wire**.

Testing Rev 1.0 revealed three hardware bottlenecks that motivated a full board redesign:
1. **Single-Sided Perfboard Pad Delamination:**  
   Because the prototype board was single-sided without plated through-holes (PTH), the copper pads had weak mechanical adhesion. Pushing female DuPont jumpers firmly onto the pin headers caused several pads to lift and tear away from the substrate.
2. **ESP32-S3 GPIO Exhaustion:**  
   Between 6 analog ADC channels (2× 2-axis joysticks + 2 potentiometers), SPI/control lines for the LoRa module, I2C for the OLED, a rotary encoder, 2 toggle switches, and 6 momentary push-buttons, the available safe GPIO pins on the ESP32-S3 DevKit proved insufficient.
3. **LoRa Module Wiring Errors:**  
   Point-to-point magnet wire routing between the ESP32-S3 and the E28-2G4M20S module introduced pin mapping mistakes that prevented reliable radio bring-up on the prototype board.

### Rev 2.0 — Custom 2-Layer KiCad PCB (In Design)
* **Factory 2-Layer PCB:** Replacing the hand-wired perfboard with a custom KiCad board featuring plated through-holes, proper ground planes, and clean header/connector footprints.
* **I2C GPIO Expansion (`MCP23017`):** Adding a socketed 16-bit **MCP23017** I2C expander (sharing the OLED's I2C bus) to handle all momentary push-buttons and toggle switches, freeing native ESP32-S3 pins for ADC inputs and SPI.
* **Corrected LoRa Routing:** Fixing all SPI and control pin connections (`MISO`, `MOSI`, `SCK`, `NSS`, `BUSY`, `DIO1`, `NRST`) for the E28-2G4M20S module directly in the KiCad schematic.

---

## Software Architecture

Like my quadcopter firmware, the controller software is developed in **PlatformIO** (C++ / Arduino framework) on top of my modular [**Robot Management System (RMS)**](https://github.com/prox1602/Robot-Management-System) framework.

Instead of a monolithic `loop()`, hardware and logic modules inherit from `IController`, register automatically with `DeviceController`, and exchange data asynchronously via RMS `Service` and `Buffer` primitives without tight class coupling:

* **Physical Input Controllers:**
  * `JoysticksController` & `Knobs` — acquire analog ADC readings from the two 2-axis joysticks and rotary potentiometers.
  * `ButtonsController` & `ToggleSwitchesController` — read momentary push-buttons and toggle switches (migrating digital switch/button I/O to the **MCP23017** I2C expander in Rev 2.0).
* **System, Configuration & UI:**
  * `SystemController` — coordinates controller state, active profile/channel mapping, and system logic.
  * `MemoryController` — persists and loads channel assignments and configuration settings in non-volatile memory.
  * `ScreenController` — renders the 128×64 OLED menu interface, channel mappings, and telemetry/status views.
  * `Package.h` — defines the data packet structure sent to target robots/drones.
* **Output & Dual-Radio Transport:**
  * `OutputController` — assembles/routes outgoing control values and frames.
  * `ESPnowController` — handles peer-to-peer wireless communication via **ESP-NOW**.
  * `RadioController` — manages 2.4 GHz **LoRa** (`E28-2G4M20S`) transmission.
* `main.cpp` — initializes RMS and drives the controller lifecycle (`setup()` / `update()`).

---

## Development Progress

### Completed
* 3D-printed handheld enclosure, front panel, battery mount, and joystick mounts.
* Rev 1.0 perfboard breakout and point-to-point wiring for ESP32-S3 and E28-2G4M20S.
* Core RMS firmware: analog/digital input scanning, OLED menu interface, channel assignment logic, and initial radio transmission routines.
* Modular RMS firmware architecture (input, UI, memory, output, ESP-NOW, and LoRa controllers).

### In Progress / Next Steps
* Designing and fabricating the Rev 2.0 custom 2-layer PCB in KiCad with `MCP23017` support.
* Updating firmware input drivers to read digital switches/buttons via `MCP23017` over I2C and verifying LoRa SPI communication.
* Finalizing packet format parity and handshake logic with the [ESP32-C3 Mini Quadcopter](https://github.com/prox1602/esp32-c3-mini-quadcopter).

---

## Repository Structure

```text
├── cad/        # 3D-printed enclosure parts (.stp): upper/bottom housing, battery & joystick mounts
├── code/       # PlatformIO project and C++ RMS firmware
├── assets/     # Rev 1.0 build and internal wiring photos
└── LICENSE     # MIT License