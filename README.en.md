# 1.85inch Touch LCD Module

English | [中文说明](./README.cn.md)

## Overview

This repository contains ESP-IDF examples, factory firmware, schematics, and mechanical files for the Waveshare 1.85inch Touch LCD Module. It can be used to verify display and touch operation and as a starting point for LVGL applications.

## Hardware Overview

| Item | Description |
| :--- | :--- |
| Display | 1.85-inch IPS LCD, 360 × 360 resolution |
| LCD controller | ST77916 |
| Touch controller | CST816S |
| Display interface | QSPI |
| Touch interface | I2C capacitive touch |
| Connectors | 15-pin GH and 18-pin FFC |
| Example boards | ESP32-S3-DEV-KIT-N16R8-M and ESP32-S3-AUDIO-Board |
| GUI library | LVGL 8.3 |

## Repository Layout

```text
.
├── dimensions/             # PDF, DXF, and STEP mechanical files
├── example/
│   └── ESP-IDF/            # ESP-IDF examples
├── Firmware/               # Factory test firmware
├── schematic/              # Schematic
├── README.cn.md
└── README.en.md
```

## ESP-IDF Examples

| Example | Connection | Function |
| :--- | :--- | :--- |
| [`1.85-S3-test`](./example/ESP-IDF/1.85-S3-test/) | 15-pin GH-to-Dupont cable to an ESP32-S3 development board | Initializes QSPI display, I2C touch, and LVGL; displays two 360 × 360 images with left/right swipe switching |
| [`1.85-S3-audio-board-test`](./example/ESP-IDF/1.85-S3-audio-board-test/) | 18-pin FFC cable to ESP32-S3-AUDIO-Board | Shows red, green, blue, and yellow screens, then starts LVGL Widgets; retains a Music Demo entry point |

## Quick Start

Recommended environment:

- ESP-IDF v5.5.4
- Target: ESP32-S3
- 16 MB Flash and 8 MB Octal PSRAM

Enter an example directory and run:

```powershell
idf.py set-target esp32s3
idf.py build
idf.py flash monitor
```

Flash, PSRAM, and custom partition settings are stored in `sdkconfig.defaults`. ESP-IDF Component Manager downloads declared dependencies during the first build.

## Factory Firmware

```text
Firmware/1.85_Touch_LCD_S3-Audio_Board.bin
```

This image is intended for functional verification with ESP32-S3-AUDIO-Board. Confirm the target, flash parameters, and flash offset before programming.

## Development Notes

- Use the 15-pin GH example for Dupont-wire development-board connections and the 18-pin FFC example for ESP32-S3-AUDIO-Board.
- Convert images to RGB565 C arrays at 360 × 360 resolution with LVGL Image Converter.
- Add new image source files to `main/CMakeLists.txt`.
- LCD traffic uses QSPI while touch traffic uses I2C; troubleshoot the buses independently.
- `LCD_RST`, `TP_RST`, and `TP_INT` are configured as NC in the current development-board example.

## Clone the Repository

Git LFS is recommended for firmware, PDF, DXF, and STEP assets:

```bash
git lfs install
git clone <repository-url>
git lfs pull
```

## License

Add a license file according to the release policy before publishing the repository.

