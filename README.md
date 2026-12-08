# Stm32_MyLib

My C++ library for STM32 firmware: thin wrappers over the HAL peripherals, display drivers with a small graphics and UI layer, drivers for the sensors and motors I use, and `zygo/` — the embedded part of my desktop library [ZygoCore](https://github.com/ValkaVales/ZygoCore).

It is the shared code of my STM32 projects. The main one today is the firmware of my quadruped robot, [RoboDog_Stm32](https://github.com/ValkaVales/RoboDog_Stm32).

## What's inside

| Folder | Contents |
|---|---|
| `Config/` | `the_lib_config.hpp`: every `USE_*` switch and what it turns on |
| `Connection/` | CAN / FDCAN (`MyCan`), I2C, SPI, UART, FSMC, S.BUS receiver |
| `Dbg/` | logging over UART (blocking or DMA), asserts, an error hook (for example, to show errors on a screen) |
| `Display/` | LCD drivers: ST7735, ST7789, ILI9341, ILI9488, SSD1306 (I2C), NT35310, NT35510, ILI9341 over a 16-bit parallel bus; XPT2046 touch; `MyGraphics` with direct or buffered (DMA) drawing; bitmap fonts; UI widgets (text, buttons, graphs) |
| `Motor/ODrive/` | ODrive-based drives on CAN (GIM6010, ODESC and others): `ODriveAxis` — one axis, its commands, states, homing to a hard stop and diagnostics; `motor_state.h` — what every drive last reported, decoded from the received CAN frames |
| `PhysicalUI/` | buttons, LED buttons, joystick, rotary encoder |
| `Pin/` | GPIO pin wrapper |
| `Radio/` | SX127x LoRa modules (`LoRa2`) |
| `Sensor/` | current and voltage: INA226 · distance: HC-SR04, VL53L0X, VL53L1X · magnetic encoder: MT6701 · motion: ADXL345, MPU6050, HMC5883L, ITG-3205 · pressure: BMP180, BMP280 |
| `Timer/` | time since start, `DeltaTimer` on the DWT cycle counter |
| `zygo/` | core types and helpers, containers, PID, AES and SHA-256, math (vectors, matrices, quaternions, big integers), joint limits, random numbers |

## Using it

The library has no build of its own: its sources are compiled as part of the application project.

1. Clone it into the STM32CubeIDE workspace folder, next to the application project, under the name `MyLib`:

   ```
   git clone https://github.com/ValkaVales/Stm32_MyLib.git MyLib
   ```

2. Import it: File → Import → General → Existing Projects into Workspace. It is a plain project and builds nothing by itself.
3. In the application project:
   - add a linked folder `MyLib` that points to `PARENT-1-PROJECT_LOC/MyLib`, and make it a source location;
   - add `${workspace_loc:/MyLib}` to the C and C++ include paths;
   - build as C++17 (`gnu++17`).
4. Put a `proj_config.h` on the include path and turn on what you need with the `USE_*` switches from `Config/the_lib_config.hpp` — for example `USE_ST7789`, `USE_FONT_7x10`, `USE_ODRIVE`, `USE_UART_LOGS`. Everything that is not switched on stays out of the build.
5. With ODrive-based drives on CAN, forward the HAL FDCAN callbacks of `main.c` to `odriveCanRxFifo0()`, `odriveCanErrorStatus()` and `odriveCanError()` from `Motor/ODrive/odrive_can_rx.h`.

The drivers use the STM32 HAL and the `main.h` that STM32CubeMX generates (pin names, peripheral handles). [RoboDog_Stm32](https://github.com/ValkaVales/RoboDog_Stm32) is a complete working example of this setup.

## Tools

`tools/zygo_diff.py` (or `tools\zygo_diff.bat`) shows where `zygo/` differs from [ZygoCore](https://github.com/ValkaVales/ZygoCore): run it after changing either copy. Files deliberately left out of the embedded copy are listed in `tools/zygo_not_on_mcu.txt`.

## Status

A personal library that changes together with my projects: there is no stable API and no versioning. Today it runs mostly on an STM32H743; there are code paths for STM32G4 and STM32F1 as well.

## License

Apache License, Version 2.0 — see [LICENSE](LICENSE) and [NOTICE](NOTICE). Copyright 2023-2026 Oleksii Kharkov. A few files are derived from third-party code under its own permissive license: see [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
