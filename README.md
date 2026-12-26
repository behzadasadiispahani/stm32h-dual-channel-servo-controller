# Dual-Channel Servo Controller & Telemetry Logger

A comprehensive embedded systems project featuring a custom **STM32H743** carrier board for dual-channel high-precision servo control, paired with a **C# WPF** desktop application for real-time telemetry logging and visualization.

---

## 🚀 Key Features

### Hardware (Custom Carrier Board)
* **MCU Core:** STMicroelectronics STM32H743 (ARM Cortex-M7 @ up to 480 MHz)
* **Dual-Channel Output:** Dedicated high-resolution PWM channels with hardware protection and noise filtering for dual servo actuation.
* **Power Management:** Isolated/regulated power rails designed to handle high-current servo transients without resetting the MCU.

### Firmware (Embedded C / STM32Cube)
* **Precision Timing:** Hardware timer-based PWM generation with deterministic update rates.
* **Telemetry Engine:** High-speed data acquisition (current, voltage, position feedback, and system status) transmitted via DMA-driven communication.
* **Modular Architecture:** Clean separation between hardware abstraction (HAL) and application control logic.

### Desktop Software (C# / WPF)
* **Real-Time Visualization:** Live plotting of servo telemetry parameters and system diagnostics.
* **Data Logging:** Automated export of telemetry sessions for post-processing and performance validation.
* **Modern UI:** Built with WPF for responsive, high-frame-rate data rendering.

---

## 📂 Repository Structure

* `Firmware/` — STM32H743 source code, peripheral configurations (`.ioc`), and control drivers.
* `Hardware/` — System architecture diagrams, schematic previews, and PCB renders.
* `Software/` — C# WPF desktop application source code (`.sln`, XAML views, and telemetry parsers).
* `Docs/` — Hardware test setup photos, telemetry plots, and validation results.

---

## 🔒 Intellectual Property & Usage Notice

**All Rights Reserved.**  
This repository is published strictly for **portfolio review, technical evaluation, and educational demonstration**. Manufacturing files (Gerbers, BOMs) and proprietary calibration algorithms are intentionally omitted. Unauthorized commercial use, reproduction, or distribution of this hardware design or software is prohibited.
