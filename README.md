# ESP32-CAM WebServer with MicroSD & Prusa Connect

A production-ready camera system for ESP32-CAM boards with local web streaming, MicroSD card storage, and Prusa Connect cloud integration.

**Status:** ✅ Production Ready | **Version:** 4.2 Enhanced

## Features

### Local Streaming
- Live MJPEG streaming to web browser
- Adjustable frame size (QVGA to UXGA)
- Adjustable JPEG quality (4-63)
- Real-time camera controls (brightness, contrast, effects)
- Motion detection with configurable sensitivity
- Responsive mobile-friendly web interface
- Support for multiple camera models (OV2640, OV3660, OV5640)

### Cloud Integration (Prusa Connect)
- Automatic camera registration to Prusa Connect app
- Live stream visible in Prusa mobile/web app
- Real-time thumbnail updates
- Remote access from anywhere
- 30-second heartbeat status reporting
- WiFi and online status monitoring

### Local Storage (MicroSD Card)
- Automatic snapshot saving with timestamps
- Video recording in MJPEG format
- Time-lapse frame sequences
- Debug logging capability
- Automatic directory management
- Free space monitoring with alerts
- Full disk protection

### Reliability & Monitoring
- Watchdog timer protection (auto-reboot on hang)
- Automatic WiFi reconnection
- Memory leak prevention
- Real-time temperature monitoring
- Frame rate tracking
- Error recovery mechanisms
- Comprehensive error handling

## Hardware Requirements

### Boards
- **ESP32-CAM** (AI Thinker - primary)
- Wrover Kit with camera
- M5Stack Camera
- ESP-EYE

### Components
- MicroSD card (16GB recommended, any speed class)
- **3.3V MicroSD card reader** (⚠️ NOT 5V!)
- USB-to-Serial adapter for programming
- 5V power supply (500mA+)
- Jumper wires

## Hardware Wiring

### MicroSD Reader → ESP32-CAM

```
CLK  → GPIO 14
MOSI → GPIO 15  
MISO → GPIO 2
CS   → GPIO 5
VCC  → 3.3V (⚠️ CRITICAL: 3.3V not 5V)
GND  → GND
```

## Quick Start (30 Minutes)

### Step 1: Install Arduino IDE
- Download Arduino IDE 2.x from [arduino.cc](https://www.arduino.cc/en/software)
- Install and open Arduino IDE

### Step 2: Install ESP32 Board
1. Go to: `Tools → Boards Manager`
2. Search: `esp32`
3. Install: `esp32 by Espressif Systems` (v3.3.6+)

### Step 3: Wire Hardware
```
MicroSD Reader → ESP32-CAM
CLK  → GPIO 14
MOSI → GPIO 15
MISO → GPIO 2
CS   → GPIO 5
VCC  → 3.3V
GND  → GND
```
⚠️ **Important:** Use 3.3V reader, NOT 5V!

### Step 4: Configure Board
1. `Tools → Board → esp32 → ESP32 Wrover Module`
2. `Tools → Upload Speed → 921600`
3. `Tools → Partition Scheme → Large APP (1.9MB APP / 190KB SPIFFS)`
4. `Tools → Port → Select your COM port`

### Step 5: Configure Software
1. Copy `myconfig.example.h` to `myconfig.h`
2. Edit the [EDIT ME] sections:

```cpp
#define SSID "your_wifi_network"
#define PASSWORD "your_wifi_password"

// Get these from https://connect.prusa3d.com/
#define ENABLE_PRUSA_CONNECT
#define PRUSA_API_TOKEN "your_token_here"
#define PRUSA_PRINTER_ID "your_printer_id"
#define PRUSA_CAMERA_ID "your_camera_id"

// Enable MicroSD snapshots
#define ENABLE_MICROSD
#define AUTOSHOT_INTERVAL 5000  // Every 5 seconds
```

### Step 6: Upload
1. Open `esp32-cam-webserver.ino`
2. Connect ESP32-CAM via USB adapter
3. **Hold GPIO 0 to GND** (important!)
4. Click **Upload**
5. Wait for "Upload successful" message

### Step 7: Verify
Open Serial Monitor (`Tools → Serial Monitor`, 115200 baud) and verify:

```
✓ WiFi connected: 192.168.x.x
✓ MicroSD card initialized successfully
✓ Camera registered with Prusa Connect successfully
✓ Heartbeat [periodic messages]
```

## Usage

### Local Web Interface
- **URL:** `http://esp32-cam.local` or `http://192.168.x.x`
- **Features:**
  - Live video stream
  - Capture snapshots (saved to MicroSD)
  - Adjust quality, frame size, effects
  - View system status

### Prusa Connect App
1. Open Prusa Connect app
2. Go to your printer
3. Camera appears in Camera tab
4. Click to view live stream
5. See thumbnail updates with each snapshot
6. Works from anywhere (with Prusa account)

### MicroSD Files
Power off camera, remove MicroSD card, insert into computer:
- `/snapshots/` - JPEG images
- `/timelapse/` - Time-lapse frames
- `/recordings/` - Video files
- `/logs/` - Debug logs

## Configuration Options

```cpp
// WiFi
#define SSID "your_ssid"
#define PASSWORD "your_password"

// Camera
#define MAX_FPS 30                      // 1-30, lower for 24/7 use
#define XCLK_FREQ_MHZ 8

// Prusa Connect (optional)
#define ENABLE_PRUSA_CONNECT
#define PRUSA_API_TOKEN "token"
#define PRUSA_PRINTER_ID "id"
#define PRUSA_CAMERA_ID "id"

// MicroSD (optional)
#define ENABLE_MICROSD
#define MICROSD_CS_PIN 5
#define AUTOSHOT_INTERVAL 5000  // 0=disabled, 5000=5 sec intervals

// Debug (optional)
#define DEBUG_DEFAULT_ON
#define DEBUG_PRUSA_CONNECT
#define DEBUG_MICROSD
```

## Troubleshooting

### MicroSD Won't Initialize
- ✅ Check 3.3V power (NOT 5V!)
- ✅ Verify wiring, especially CS → GPIO 5
- ✅ Try different MicroSD card
- ✅ Reformat card as FAT32

### Camera Offline in Prusa Connect
- ✅ Check WiFi connected (Serial Monitor shows IP)
- ✅ Verify API token is correct
- ✅ Restart camera
- ✅ Wait 2-3 minutes for cloud sync

### No Live Stream
- ✅ Verify WiFi connected
- ✅ Try: `http://esp32-cam.local` or camera IP
- ✅ Reduce Quality slider (20-30)
- ✅ Restart camera

### Snapshots Not Saving
- ✅ Check MicroSD initialized (Serial shows success)
- ✅ Verify card has free space (>10MB)
- ✅ Check `/snapshots` folder exists on card
- ✅ Verify `AUTOSHOT_INTERVAL` not 0 in config

### Upload Fails
- ✅ Hold GPIO 0 to GND during upload
- ✅ Verify USB adapter connection
- ✅ Try different USB cable
- ✅ Check correct COM port selected

## Performance Tuning

### For 24/7 Operation
```cpp
#define MAX_FPS 5
#define AUTOSHOT_INTERVAL 300000    // Every 5 minutes
```

### For High Quality
```cpp
#define MAX_FPS 30
#define AUTOSHOT_INTERVAL 5000      // Every 5 seconds
// In web UI: Quality 10-15, Frame Size SXGA
```

### For Minimal Bandwidth
```cpp
#define MAX_FPS 10
#define AUTOSHOT_INTERVAL 60000     // Every minute
// In web UI: Quality 20-25, Frame Size QVGA
```

## Storage Estimates

- **Snapshot size:** 30-80 KB each (depends on quality/resolution)
- **Video:** ~200MB per hour
- **16GB card:** ~5 days of 5-second snapshots
- **Recommended:** Keep >10% free space

## API Reference

### REST Endpoints

**Capture Image:**
```
GET /capture
```

**Get Stream:**
```
GET /stream
```

**Camera Status:**
```
GET /status
```

**Control Commands:**
```
GET /cmd?var=framesize&value=1
GET /cmd?var=quality&value=25
GET /cmd?var=brightness&value=1
GET /cmd?var=contrast&value=0
GET /cmd?var=saturation&value=0
```

See [API.md](API.md) for complete API documentation.

## Build Information

**Arduino IDE Settings:**
- Board: ESP32 Wrover Module
- Upload Speed: 921600
- Partition Scheme: Large APP (1.9MB APP / 190KB SPIFFS)
- Core: v3.3.6 or later

**PlatformIO:**
```ini
[env:esp32cam]
platform = espressif32
board = esp32wrover
framework = arduino
upload_speed = 921600
```

## New in Version 4.2

- ✅ Full MicroSD card support (snapshots, video, time-lapse, logs)
- ✅ Prusa Connect cloud integration (registration, heartbeat, sync)
- ✅ Motion detection system (hash-based)
- ✅ Enhanced error handling and recovery
- ✅ Memory leak prevention
- ✅ Temperature monitoring
- ✅ ESP32 Core v3.3.6+ support
- ✅ Comprehensive documentation

## Project Structure

```
esp32-cam-webserver/
├── esp32-cam-webserver.ino      Main sketch
├── app_httpd.cpp                HTTP server
├── camera_pins.h                Pin definitions
├── myconfig.example.h            Configuration example (copy to myconfig.h)
├── myconfig.sample.h             Configuration template
├── css.h                         Web interface styling
├── index_*.h                     HTML interfaces
├── src/
│   ├── prusa_connect.h          Prusa Connect integration
│   ├── microsd_manager.h        MicroSD card manager
│   ├── camera_debug_utils.h     Debug utilities
│   └── ...
├── README.md                     This file
├── API.md                        API documentation
├── LICENSE                       Apache 2.0
└── CONTRIBUTING.md              Contributing guidelines
```

## License

Apache License 2.0 - See [LICENSE](LICENSE) file for details.

## Original Project

Based on [easytarget/esp32-cam-webserver](https://github.com/easytarget/esp32-cam-webserver)

Enhancements:
- MicroSD card storage support
- Prusa Connect cloud integration
- Motion detection system
- Enhanced stability and error handling
- ESP32 Core v3.3.6+ compatibility

## Support

### Getting Help
1. Check this README and [API.md](API.md)
2. Enable `DEBUG_DEFAULT_ON` in myconfig.h
3. Watch Serial Monitor (115200 baud)
4. Check hardware wiring diagram (in myconfig.example.h)

### Reporting Issues
- Verify hardware wiring is correct
- Ensure ESP32 Core v3.3.6+ is installed
- Check MicroSD card is 3.3V (not 5V)
- Provide Serial Monitor output

## Contributing

Contributions welcome! See [CONTRIBUTING.md](CONTRIBUTING.md) for guidelines.

## Changelog

See [CHANGELOG.md](CHANGELOG.md) for version history and updates.

---

**Made with ❤️ for Prusa 3D printer owners and ESP32 enthusiasts**

For detailed setup instructions and troubleshooting, see project documentation.
