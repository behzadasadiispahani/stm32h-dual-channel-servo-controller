# Dual-Channel Servo Controller & Telemetry Logger

An integrated embedded hardware and desktop software platform built around a custom **STM32H743** board and a **C# WPF** utility (*Servo Adjuster*) for precise dual-channel servo actuation, automated sweep testing, and power telemetry.

## 🚀 Key Features

### Hardware (Custom Carrier Board)
* **Core Processor:** STMicroelectronics **STM32H743VIT6** (ARM Cortex-M7) with dedicated ferrite-bead power rail filtering and isolated analog ground (`AGND`).
* **Programmable Power Architecture:** Synchronous buck converter (**LM5116**) paired with a digital potentiometer (**TPL0102** over I2C) for software-adjustable servo supply voltage, alongside isolated 5V/3.3V rails (**MAU202** / **RT9013**).
* **Precision Sensing:** High-side current measurement via 1 mΩ shunt resistors and **INA240** current-sense amplifiers, supplemented by an external 12-bit ADC (**MCP3208**) and **TLV6001** op-amp buffers.

### Firmware (Embedded C - Keil)
* **Deterministic PWM Control:** Hardware timer-driven PWM channels with independent channel addressing (`Servo 1 ID` / `Servo 2 ID`) and software-enforced boundary protection.
* **Safety & Supply Interlock:** Real-time over-current monitoring and remote power-stage switching (`Supply Control`) via RS232 at 115200 bps.

### Desktop Software — *Servo Adjuster* (C# - WPF)
* **Motion & Endurance Testing:** Independent channel sweep configuration (`From` / `To` angles) supporting both single-cycle (**One-Time**) and continuous back-and-forth (**Continue**) durability runs with real-time angular gauges.
* **Safety Limits & Power Control:** Configurable travel boundaries (`MinDegree` / `MaxDegree`), per-channel current thresholds (`MaxCurrent`), and one-click servo power rail toggling (`Supply ON/OFF`).
* **Real-Time Telemetry & Logging:** Instantaneous monitoring of **Battery Voltage**, **Supply Voltage**, and **Supply Current (mA)**, paired with an exportable event and diagnostic log console.

---

## 📂 Repository Structure

* `Firmware/` — STM32H743 source code, peripheral configurations (`.ioc`), and control drivers.
* `Hardware/` — System architecture diagrams, schematic previews, and PCB renders.
* `Console/` — C# WPF desktop application source code (`.sln`, XAML views, and telemetry parsers).

---

#### 🔧 Hardware Design (PCB & Assembly)
<table>
  <tr>
    <td align="center" width="50%">
      <img src="https://github.com/behzadasadiispahani/stm32h-dual-channel-servo-controller/blob/main/Hardware/PCB.png" alt="Hardware Test Setup" width="100%"/>
      <br />
      <sub><b>Custom STM32H743 Carrier Board (Top View)</b></sub>
    </td>
    <td align="center" width="50%">
      <img src="https://github.com/behzadasadiispahani/stm32h-dual-channel-servo-controller/blob/main/Hardware/Front.png" alt="Custom STM32H743 PCB" width="100%"/>
      <br />
      <sub><b>Top Layer / Altium 3D Layout</b></sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <img src="https://github.com/behzadasadiispahani/stm32h-dual-channel-servo-controller/blob/main/Hardware/Back.png" alt="PCB Back View or 3D Render" width="100%"/>
      <br />
      <sub><b>Bottom Layer / Altium 3D Layout</b></sub>
    </td>
    <td align="center" width="50%">
      
    </td>
  </tr>
</table>

#### 💻 Companion Software (C# WPF Suite)
<table>
  <tr>
    <td align="center" width="50%">
      <img src="https://github.com/behzadasadiispahani/stm32h-dual-channel-servo-controller/blob/main/Console/UI%20Servo%20Adj.png" alt="Servo Adjuster WPF UI" width="100%"/>
      <br />
      <sub><b>Servo Adjuster & Real-Time Control UI</b></sub>
    </td>
    <td align="center" width="50%">
      <img src="https://github.com/behzadasadiispahani/stm32h-dual-channel-servo-controller/blob/main/Console/LOG.jpg" alt="Servo Adjuster WPF UI" width="100%"/>
      <br />
      <sub><b>Sample Logs</b></sub>
    </td>
  </tr>
</table>

---

## 🔒 Intellectual Property & Usage Notice

**All Rights Reserved.**  
This repository is published strictly for **portfolio review, technical evaluation, and educational demonstration**. Manufacturing files (Gerbers, BOMs) and proprietary calibration algorithms are intentionally omitted. Unauthorized commercial use, reproduction, or distribution of this hardware design or software is prohibited.
