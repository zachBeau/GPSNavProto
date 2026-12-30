# GPSNavProto

A handheld GPS navigator prototype: enter a target coordinate on a 4.3" touchscreen, and the device shows your live position, distance and direction to the target.

Built with ESP-IDF 6.1, LVGL 9.6 and C++ on a Sunton ESP32-8048S043C (ESP32-S3).

> **Status:** prototype

![GPSNavProto](docs/20261229_152755.jpg)
![GPSNavProto](docs/20261229_152812.jpg)
![GPSNavProto](docs/20261229_152851.jpg)
![GPSNavProto](docs/20261229_152937.jpg)
![GPSNavProto](docs/20261229_152944.jpg)
![GPSNavProto](docs/20261229_152953.jpg)
![GPSNavProto](docs/20261229_153002.jpg)
![GPSNavProto](docs/20261229_153041.jpg)
![GPSNavProto](docs/20261229_153052.jpg)

 <!-- Add a photo of the device here, e.g. ![GPSNavProto](docs/images/device.jpg) -->

## Features

- Splash screen with logo (tap or wait 3 s to continue)
- Live GPS readout from NMEA `$GNRMC` sentences: UTC time, date, fix, latitude/longitude, speed and course
- Background color shows satellite fix state: **red** = no fix, **blue-grey** = fix
- Tabbed UI: GPS data table, location, navigation and set-target screens
- Target entry with an on-screen number pad (degrees and decimal minutes; S and W entered as negative)
- Great-circle distance (haversine) and bearing to the target
- Tear-free display: two frame buffers swapped in sync with the panel
- Arrow pointing to the target, using GPS course while moving
- (planned) QMC5883L compass heading for direction while standing still. 

## Hardware

| Part | Notes |
| --- | --- |
| Sunton ESP32-8048S043C_I | ESP32-S3 (WROOM-1 N16R8: 16 MB flash, 8 MB octal PSRAM), 4.3" 800×480 IPS RGB panel, GT911 capacitive touch |
| Sequre M10-25Q GPS | u-blox M10 GPS, UART, 38400 baud default; includes a QMC5883L compass on I2C. On the module I used the compass I2C pins are not functional and not used. |
| USB-C cable | Power and flashing |

-NOTE: On the Sequre M10-25Q GPS module used for this project, the SDA and SCL pins were non-functioning. Compass functionality is pending replacement module. 

### Wiring

The GPS is receive-only: only the module's TX line is used.

| Module wire | Board header | ESP32 pin |
| --- | --- | --- |
| VCC | P1 pin 1 | 5 V |
| GND | P1 pin 4 | GND |
| TX | P3 pin 2 (or P4 pin 4) | GPIO18 (UART1 RX) |
| RX | not connected | — |
| SDA (compass) | P3 pin 3 (non-functional)| GPIO19 (shared with touch) |
| SCL (compass) | P3 pin 4 (non-functional)| GPIO20 (shared with touch) |

- The ESP32-8048S043C_I board has two free pins, the GPIO17 and GPIO18. GPIO18 is used as TX leaving only GPIO17 for other uses.
- The compass shares the touch controller's I2C bus. Addresses: GT911 = 0x5D (or 0x14), QMC5883L = 0x0D. (planned when compass functionality is complete, see hardware note)
- Don't connect another 5 V supply to P1 while USB is plugged in: P1 pin 1 is also a power input.

## Requirements

- ESP-IDF **6.1** (target `esp32s3`)
- Managed components (downloaded automatically on first build; exact versions in `dependencies.lock`):
  - `lvgl/lvgl` 9.6.0
  - `espressif/esp_lvgl_port` 2.9.3
  - `espressif/esp_lcd_touch_gt911` 1.2.2
- Optional: CLion or VS Code with the ESP-IDF extension

## Getting started

1. Clone the repository:
   ```bash
   git clone <repository-url>
   cd GPSNavProto
   ```
2. Open an ESP-IDF terminal (on Windows, the ESP-IDF PowerShell with the venv active).
3. Set the target and build:
   ```bash
   idf.py set-target esp32s3
   idf.py build
   ```
4. Flash and open the serial monitor (replace `COM5` with your port):
   ```bash
   idf.py -p COM5 flash monitor
   ```

On a good boot the log shows the touch controller and GPS starting:

```
I (...) GPS_Setup: UART initialized
I (...) GPS: Listening on GPIO18 at 38400 baud
I (...) ...: GT911 ready at 0x5D
```

The splash screen appears, then the main screen. The background stays red until the GPS gets a fix, which can take a minute or more outdoors on a cold start.

## Usage

| Tab | What it shows |
| --- | --- |
| GPS DATA | Table of the latest RMC data: time, date, fix, position, speed, course |
| Location | Current latitude and longitude in large text |
| Nav | Compass dial (currently a demo animation) |
| Set Target | Four boxes for target latitude/longitude degrees and minutes, a number pad, and a **Calculate Target** button |

To set a target, tap each box, enter the value on the number pad and press ✓, then press **Calculate Target**. For south latitudes and west longitudes, enter the degrees as negative (for example `-97`).

- NOTE: Currently does not support -0 degree input. 

## Configuration

`sdkconfig.defaults` holds the project's settings. It is only applied when `sdkconfig` is first created, so after changing it, delete `sdkconfig` (or run `idf.py fullclean`) and rebuild, or change the setting in `idf.py menuconfig`.

| Setting | Value | Why |
| --- | --- | --- |
| `CONFIG_ESPTOOLPY_FLASHSIZE_16MB` | y | The module has 16 MB flash |
| `CONFIG_SPIRAM_MODE_OCT`, `CONFIG_SPIRAM_SPEED_80M` | y | 8 MB octal PSRAM at full speed; the frame buffers live here |
| `CONFIG_SPIRAM_XIP_FROM_PSRAM` | y | Frees flash bandwidth for the RGB panel |
| `CONFIG_ESP32S3_DATA_CACHE_LINE_64B` | y | More PSRAM bandwidth; prevents the image drifting |
| `CONFIG_LCD_RGB_RESTART_IN_VSYNC` | y | Recovers the panel cleanly if it falls behind |
| `CONFIG_ESP_MAIN_TASK_STACK_SIZE` | 8192 | Room for building the UI in `app_main` |
| `CONFIG_COMPILER_OPTIMIZATION_PERF` | y | Faster LVGL drawing |
| `CONFIG_LV_OS_FREERTOS`, `CONFIG_LV_DRAW_SW_DRAW_UNIT_CNT` | y, 2 | LVGL draws on both cores |
| `CONFIG_LV_FONT_MONTSERRAT_10` … `_30` | y | Fonts used by the UI |
| `CONFIG_ESP_SYSTEM_PANIC_PRINT_HALT` | y | A crash stops with its message instead of reboot-looping |
| `CONFIG_ESP_COREDUMP_ENABLE_TO_FLASH` | y | Saves a core dump to flash for debugging crashes |
| `CONFIG_PARTITION_TABLE_CUSTOM` | `partitions.csv` | Custom partition table, below |

### Partition table

| Name | Size | Purpose |
| --- | --- | --- |
| nvs | 24 KB | Non-volatile storage (Wi-Fi/PHY data; not used by the app yet) |
| phy_init | 4 KB | RF calibration data |
| factory | 4 MB | The application |
| coredump | 64 KB | Core dump after a crash |

## Project structure

```
GPSNavProto/
├── main/
│   └── GPSNavProto.cpp      app_main: init board and GPS, build the UI
├── components/
│   ├── board/               RGB panel, double-buffered LVGL port, GT911 touch, I2C bus, backlight
│   ├── gps/                 UART1 driver, GPS task, NMEA RMC parser, gpsData class
│   ├── nav/                 Navigation class: target, haversine distance, bearing
│   └── ui/                  Splash screen, main tab view, tabs, number-pad keyboard, logo image
├── partitions.csv
├── sdkconfig.defaults
└── dependencies.lock
```

## How it works

1. **Board** (`components/board`) sets up the backlight (off), the I2C bus on GPIO19/20, the GT911 touch controller and the RGB panel with two frame buffers in PSRAM, then starts the LVGL port.
2. **GPS** (`components/gps`) installs UART1 at 38400 baud on GPIO18 and starts a FreeRTOS task. The task finds `$GNRMC` sentences, splits the fields and stores the result in a `gpsData` object protected by a mutex. `gps::gpsLatest()` returns a copy.
3. **UI** (`components/ui`) is built under the LVGL lock. The first frame is drawn with `lv_refr_now()` before the backlight turns on, which hides startup lines. An `lv_timer` every 1.5 s takes a GPS snapshot, updates the tabs and changes the background color when the fix state changes.
4. **Nav** (`components/nav`) holds the target and computes distance (haversine, Earth radius 6,371 km) and the initial bearing from a GPS snapshot. The math is done in `double` and returned as `float`.

Error policy: setup functions return `esp_err_t` through `ESP_RETURN_ON_ERROR`, and `app_main` checks them with `ESP_ERROR_CHECK`, so a hardware problem stops the device with a clear message. "No GPS fix yet" is normal and not an error.

## Board quirks

| Problem | Fix |
| --- | --- |
| GT911 answers at 0x5D or 0x14 (its INT pin isn't connected) | Reset it once in code, then try 0x5D, then 0x14 |
| Touch only reaches ~480 px wide (GT911 firmware set for 480×272) | Scale touch: x × 800/480, y × 480/272 |
| Picture shifts or flickers under load | PSRAM at 80 MHz, 64-byte cache lines, restart in VSYNC |
| White lines at power-up | Draw the first frame before turning on the backlight |
| Tearing on animations | Two frame buffers, `direct_mode`, `avoid_tearing` |
| White blocks over moving widgets | `bb_mode = true` (bounce buffers are in use) |

## Known issues

- The QMC5883L compass on the GPS module doesn't answer on I2C (an I2C scan finds only the GT911). The wiring has been checked; the module may be faulty.
- The Nav tab's compass dial runs a demo animation, not real heading data.
- The target isn't checked for valid ranges yet.
- Course from the GPS is undefined when standing still.

## Roadmap

- [x] Display, touch and tear-free double buffering
- [x] GPS UART and NMEA RMC parser
- [x] Tabbed UI with fix-state background
- [x] Target entry with number pad
- [x] Haversine distance and bearing
- [x] Show distance and bearing to the target on the Nav tab
- [x] Arrow to the target using GPS course (course)
- [ ] Working magnetometer for heading while stationary
- [ ] Save the target in NVS

## License

Apache-2.0. See [LICENSE](LICENSE).

Copyright 2026 Zach Beauchamp and projectIcarus.

## Credits

- [LVGL](https://lvgl.io) graphics library
- Espressif [ESP-IDF](https://github.com/espressif/esp-idf), `esp_lvgl_port` and `esp_lcd_touch_gt911` components

