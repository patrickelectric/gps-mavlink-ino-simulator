# GPS MAVLink INO Simulator

ESP32-C3 firmware that simulates a GPS device sending MAVLink v2 position messages over serial.
A web interface with an interactive map lets you set the vehicle position by clicking or entering coordinates.

## Hardware

- ESP32-C3 DevKitM-1
- GC9A01 240x240 round LCD (SPI: DC=GPIO2, CS=GPIO10, SCK=GPIO6, MOSI=GPIO7, backlight=GPIO3)

Based on the hardware from [patrickelectric/car-round-display](https://github.com/patrickelectric/car-round-display).

## Features

- Interactive map (Leaflet.js / OpenStreetMap) served from the ESP32 web server
- Click map or drag marker to set GPS position
- Manual coordinate input
- MAVLink v2 messages over serial at 57600 baud:
  - `HEARTBEAT` (1 Hz)
  - `GPS_RAW_INT` (5 Hz)
  - `GLOBAL_POSITION_INT` (5 Hz)
- Round display shows WiFi connection status and IP address
- OTA firmware updates over WiFi

## Setup

### 1. Clone with submodules

```bash
git clone --recurse-submodules <repo-url>
```

Or if already cloned:

```bash
git submodule update --init
```

### 2. Configure WiFi

Edit `src/wifi_credentials.h` and set your WiFi credentials:

```cpp
constexpr const char* WIFI_SSID = "YOUR_SSID";
constexpr const char* WIFI_PASSWORD = "YOUR_PASSWORD";
```

### 3. Build and flash (USB)

```bash
platformio run -e esp32c3 -t upload
```

### 4. Use

1. The round display shows the WiFi connection status and IP address once connected
2. Open the displayed IP address in a browser (device must be on the same network)
3. Click on the map or enter coordinates to set the simulated GPS position
4. Connect to the ESP32's serial port at 57600 baud to receive MAVLink messages (e.g. with QGroundControl)

### 5. OTA updates (after first USB flash)

Update `upload_port` in `platformio.ini` with the IP shown on the display, then:

```bash
platformio run -e esp32c3_ota -t upload
```

## Default Position

Florianopolis, Brazil: -27.5954, -48.5480
