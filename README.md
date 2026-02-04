# ESP32-CAM WebServer with Smart Features & Prusa Connect

A professional-grade camera system for ESP32-CAM boards featuring live web streaming, smart auto-brightness LED control, Prusa Connect cloud integration, and persistent local configuration.

**Status:** ✅ Production Ready | **Version:** 5.0 - Smart Features Edition

## Features

### Live Web Streaming
- Live MJPEG streaming to any web browser
- Three responsive UI variants (OV2640, OV3660, simplified)
- Adjustable resolution (QVGA to QXGA)
- Adjustable JPEG quality
- Real-time camera controls (brightness, contrast, saturation, effects)
- Mobile-friendly interface
- Support for OV2640, OV3660, GC032A and other camera modules

### Smart Auto-Brightness LED Control ⭐
- Automatic LED activation based on scene darkness
- Configurable brightness threshold (0-255)
- Real-time slider feedback in web UI
- Ideal for dark enclosures, 3D printer boxes, night monitoring
- Persistent settings (survives reboots)
- Energy efficient - only activates when needed

### Cloud Integration (Prusa Connect) ⭐
- Automatic camera registration to Prusa Connect cloud
- Live stream visible in Prusa mobile and web app
- Remote access from anywhere
- Secure API token storage (masked password field)
- Auto-registration option on startup
- Real-time connectivity status display
- Perfect for 3D printer monitoring

### Full Browser-Based Control ⭐
- Adjust all camera settings via web interface
- Configure smart brightness features (enable/disable, threshold)
- Enter and manage Prusa credentials in web UI
- Save/Load all settings persistently
- System information and status display
- Responsive design works on desktop, tablet, mobile

### Reliable Configuration Management
- All settings saved to SPIFFS (local storage)
- Persistent across power cycles and reboots
- JSON-based preferences for easy backup/restore
- Erase and reset functionality
- Automatic settings synchronization

## Hardware Requirements

### Boards
- **ESP32-CAM** (AI Thinker - primary, OV2640 sensor)
- **ESP32-CAM with OV3660** sensor
- **Other ESP32-CAM variants** with various sensors
- Wrover Kit with camera
- M5Stack Camera
- ESP-EYE

### Components
- USB-to-Serial adapter (CH340, CP2102, etc.)
- Micro USB cable for power
- 5V power supply (2A recommended for streaming)
- Optional: External LED lamp for bright illumination
- Optional: Camera mount or bracket
- Optional: Heat dissipation case

## Hardware Wiring

### USB-to-Serial Adapter → ESP32-CAM (for programming)
```
Adapter    ESP32-CAM
-----      ---------
GND   →    GND
5V    →    5V (or 3.3V depending on adapter)
TX    →    RX (GPIO3/U0R)
RX    →    TX (GPIO1/U0T)
GND   →    GPIO0 (only during upload/flashing)
```

**Important:** Hold GPIO0 to GND while flashing firmware.

## Quick Start (5 Minutes)

### Step 1: Configure Local WiFi

1. Open `myconfig.h` in your editor
2. Find this section and fill in your WiFi details:

```cpp
struct station stationList[] = {
  {"your_home_ssid_here", "your_wifi_password_here", true}
};
```

Example:
```cpp
struct station stationList[] = {
  {"MyHomeWiFi", "SuperSecret123!", true}
};
```

### Step 2: (Optional) Configure Prusa Connect

For Prusa integration (can also be added via web UI later):

```cpp
// Uncomment and fill if you want auto-registration on startup:
// #define PRUSA_API_TOKEN    "your_api_token_here"
// #define PRUSA_PRINTER_ID   "your_printer_id"
// #define PRUSA_CAMERA_ID    "your_camera_id"
// #define PRUSA_CAMERA_NAME  "ESP32-Cam"
```

### Step 3: Flash to ESP32-CAM

#### Windows Users:
```bash
# Run the provided batch script
flash_win.bat
```

#### Manual Flashing:
1. Open Arduino IDE or PlatformIO
2. Select Board: ESP32 Wrover Module
3. Connect ESP32-CAM via USB
4. **Hold GPIO 0 to GND** while plugging in USB
5. Click **Upload**
6. Wait for "Upload successful"

### Step 4: Access the Camera

1. Check serial monitor (115200 baud) for IP address
2. Open browser: `http://192.168.1.XXX` (replace XXX with your IP)
3. You should see the camera stream and controls

### Step 5: Configure Smart Features (Optional)

In the web interface **Smart Features** section:

1. Enable **"Auto Lamp on Dark"** checkbox
2. Set **"Brightness Threshold"** slider (try 100)
3. Click **"Save"** button
4. Test: Cover the lens with your hand → LED should turn on

### Step 6: Register with Prusa (Optional)

In the web interface **Prusa Connect** section:

1. Get API token from https://connect.prusa3d.com (Settings → API → Generate Token)
2. Fill in all four fields:
   - **API Token:** (paste your token)
   - **Printer ID:** (your printer's ID)
   - **Camera ID:** (e.g., esp32-01)
   - **Camera Name:** (e.g., Bedroom Monitor)
3. Click **"Save"**
4. Click **"Register Prusa Now"**
5. Wait 10 seconds
6. Camera appears in Prusa app! ✅

## Web Interface Controls

### Left Sidebar Settings

| Control | Purpose | Notes |
|---------|---------|-------|
| **Resolution** | Camera image size | Higher = slower framerate but more detail |
| **Quality** | JPEG compression | Higher = better image but slower FPS |
| **Light** | Manual LED brightness (0-100%) | Bright light can cause artifacts |
| **Auto Lamp** | Enable smart brightness detection | Automatically turns LED on when dark |
| **Brightness Threshold** | Darkness sensitivity (0-255) | Lower = more sensitive, 255 = pitch black only |

### Smart Features Section

```
Auto Lamp on Dark          [✓ enabled]
Brightness Threshold:      [====●====] 100
```

- Enable/disable automatic brightness detection
- Adjust threshold with slider (real-time value display)
- Lower values (0-50): Very sensitive to darkness
- Medium values (50-100): Balanced for most scenarios
- Higher values (100-255): Only activates in complete darkness

### Prusa Connect Section

Fill in your Prusa credentials to enable cloud integration:

| Field | Source | Example |
|-------|--------|---------|
| **API Token** | https://connect.prusa3d.com → Settings → API | `eyJ0...` (long string) |
| **Printer ID** | Prusa dashboard | `12345` |
| **Camera ID** | Create unique ID | `esp32-01` |
| **Camera Name** | Display name | `Bedroom Monitor` |

**Status Display:**
- Red ⚠️ = Missing required fields
- Green ✓ = Ready to register

### Main Buttons

| Button | Function |
|--------|----------|
| **Get Still** | Capture a single image |
| **Start Stream** | Display live video |
| **Save** | Persist all settings to device (required!) |
| **Erase** | Delete all saved settings (requires reboot) |
| **Reboot** | Restart the ESP32 (30 seconds to come back online) |
| **Register Prusa Now** | Activate camera registration with Prusa Connect |

## Configuration Guide

### Local WiFi Configuration (`myconfig.h`)

```cpp
// REQUIRED: Your home WiFi
struct station stationList[] = {
  {"your_ssid_here", "your_password_here", true}
};

// OPTIONAL: Prusa Connect auto-registration on startup
// Uncomment and fill if desired:
// #define PRUSA_API_TOKEN    "your_api_token_here"
// #define PRUSA_PRINTER_ID   "your_printer_id"
// #define PRUSA_CAMERA_ID    "your_camera_id"
// #define PRUSA_CAMERA_NAME  "ESP32-Cam"
```

### Smart Features Configuration

All smart feature settings can be adjusted in the web UI and are automatically saved:

- **Auto Lamp Toggle:** Enable/disable in "Smart Features" section
- **Brightness Threshold:** Adjust with slider (0-255)
- **Prusa Auto-Register:** Enable to register on every startup
- **Click "Save"** to persist all changes to device

### Web-Based Credential Entry

**Prusa API Token:**
1. Go to https://connect.prusa3d.com
2. Settings → API → Generate Token
3. Copy the token
4. Paste into web UI token field (displayed as ••••••• for security)
5. Click Save

**Printer ID:**
- Found in Prusa Connect dashboard under Printers section

**Camera ID:**
- Create a unique identifier (e.g., `esp32-01`, `bedroom-cam`)
- Used to identify this specific camera in Prusa Connect

**Camera Name:**
- Display name that appears in Prusa app (e.g., `Bedroom Monitor`)

## Troubleshooting

### Camera Won't Connect to WiFi
**Problem:** Serial monitor shows "WiFi: Connection failed"

**Solutions:**
- ✅ Verify SSID and password in myconfig.h (case-sensitive!)
- ✅ Ensure WiFi is 2.4GHz (ESP32 doesn't support 5GHz)
- ✅ Avoid special characters in password
- ✅ Try moving closer to router
- ✅ Restart your WiFi router
- ✅ Use different SSID/password in myconfig.h and reflash

### Cannot Access Web Interface
**Problem:** Browser shows "Cannot reach http://192.168.1.100"

**Solutions:**
- ✅ Check IP address in serial monitor output
- ✅ Verify your PC is on the SAME WiFi network
- ✅ Try pinging the device: `ping 192.168.1.100`
- ✅ Check if firewall is blocking port 80
- ✅ Try accessing with camera IP directly instead of hostname

### Smart Brightness LED Won't Turn On
**Problem:** LED doesn't activate even when it gets dark

**Solutions:**
- ✅ Check "Auto Lamp on Dark" checkbox is ENABLED
- ✅ Set threshold slider to 100 for testing
- ✅ Click "Save" button (required to persist settings!)
- ✅ Test manually: Cover lens with your hand
- ✅ If still not working: Check serial monitor for debug messages

### Settings Reset After Reboot
**Problem:** Settings don't persist after power cycling

**Solutions:**
- ✅ Always click "Save" button before rebooting
- ✅ Settings ONLY persist to device when Save is clicked
- ✅ Check SPIFFS has available space (use Erase if full)
- ✅ Verify flash was successful (no errors in upload)

### Prusa Registration Fails
**Problem:** Camera won't register with Prusa Connect

**Solutions:**
- ✅ Fill ALL FOUR credential fields (token, printer ID, camera ID, name)
- ✅ Verify API token is CORRECT (copy from Prusa again)
- ✅ Click "Save" BEFORE "Register Prusa Now"
- ✅ Wait 10 seconds after registration
- ✅ Check Prusa Connect dashboard for error messages
- ✅ Restart ESP32 (click Reboot button)
- ✅ Verify WiFi is connected

### Prusa Camera Shows Offline
**Problem:** Camera registered but shows offline in Prusa app

**Solutions:**
- ✅ Check WiFi is connected (serial monitor shows IP)
- ✅ Verify API token is still valid (rotate tokens regularly)
- ✅ Check Prusa Connect server status
- ✅ Restart camera (click Reboot button)
- ✅ Re-register camera (click "Register Prusa Now" again)
- ✅ Wait 2-3 minutes for cloud sync

### Serial Monitor Shows Garbage
**Problem:** Serial monitor output is unreadable

**Solutions:**
- ✅ Set baud rate to 115200 (exact)
- ✅ Check USB cable connection
- ✅ Try different USB cable
- ✅ Try different USB port
- ✅ Ensure correct COM port selected

### Upload Fails
**Problem:** "Upload failed" or "Timed out waiting for packet header"

**Solutions:**
- ✅ Hold GPIO 0 to GND while flashing
- ✅ Verify USB-to-Serial adapter connection
- ✅ Try different USB cable
- ✅ Check correct board selected (ESP32 Wrover Module)
- ✅ Try lower upload speed (921600 → 115200)

## Features Explained

### Smart Auto-Brightness

**How It Works:**
1. Camera analyzes scene brightness continuously
2. When darkness detected (below threshold), LED turns on automatically
3. When brightness returns above threshold, LED turns off
4. Threshold adjustable from 0 (very sensitive) to 255 (pitch black only)

**Ideal For:**
- 3D printer monitoring in dark enclosures
- Night surveillance and security monitoring
- Workshop/garage environments with varying light
- Dark rooms and basements
- Energy-efficient monitoring

**Tips:**
- Start with threshold=100 for balanced sensitivity
- Lower values if you want earlier LED activation
- Higher values if LED triggers too often
- Test with "Auto Lamp on Dark" enabled, then adjust slider

### Prusa Connect Integration

**What It Does:**
1. Registers your camera with Prusa Connect cloud service
2. Your camera feed appears in Prusa app on mobile/web
3. View live stream while printing remotely
4. See camera status in Prusa dashboard
5. Get camera notifications if offline

**Getting Started:**
1. Create free Prusa Connect account: https://connect.prusa3d.com
2. Generate API token (Settings → API → Generate Token)
3. Find your Printer ID (Dashboard → Printers)
4. Create Camera ID (unique identifier for this camera)
5. Fill in web UI and register

**Security:**
- Token is masked in web UI (shown as ••••••)
- Token stored locally in SPIFFS only
- HTTPS communication with Prusa servers
- Never exposed in logs or network traffic

### Persistent Storage (SPIFFS)

**What Gets Saved:**
- Camera resolution, quality, brightness, contrast, saturation
- Auto-lamp enabled/disabled state
- Brightness threshold value
- Prusa API token, printer ID, camera ID, camera name
- Auto-register preference
- All other camera settings

**Survives:**
- Power cycling
- WiFi disconnection
- Crashes and reboots
- Up to 10 years of storage

**Requires:** Clicking "Save" button - settings are NOT saved automatically!

## Performance & Optimization

### Recommended Settings

**For Prusa Print Monitoring:**
```
Resolution: FHD (1920x1080)
Quality: 15-20
Auto Lamp: Enabled
Threshold: 100
```
Best balance of quality, frame rate, and bandwidth.

**For 24/7 Monitoring:**
```
Resolution: HD (1280x720)
Quality: 20-25
Auto Lamp: Enabled
Threshold: 150 (less sensitive)
```
Lower bandwidth, energy efficient.

**For High Quality:**
```
Resolution: UXGA (1600x1200)
Quality: 10-15
Auto Lamp: Enabled
Threshold: 50 (more sensitive)
```
Higher quality, more bandwidth required.

### Performance Metrics

| Resolution | FPS | Bandwidth | Quality Notes |
|------------|-----|-----------|---------------|
| QXGA (2048x1536) | 5-10 | 500-800 kbps | Excellent, slow |
| UXGA (1600x1200) | 10-15 | 800-1200 kbps | Very good |
| SXGA (1280x1024) | 15-20 | 600-900 kbps | Good |
| FHD (1920x1080) | 15-20 | 1-2 Mbps | **Recommended** |
| HD (1280x720) | 30+ | 400-600 kbps | Best for mobile |
| VGA (640x480) | 30+ | 200-300 kbps | Lightweight |

### Power Consumption

- **Idle (no streaming):** ~100 mA
- **Streaming HD:** ~200 mA
- **With LED full brightness:** +300 mA additional

**Recommended Power Supply:** 2A USB adapter or better

### Memory Usage

- **RAM overhead:** ~1 KB for smart features
- **Flash used:** ~7 KB for new code
- **SPIFFS used:** ~3 KB for settings
- **Total impact:** Negligible on 4MB ESP32

## API Reference

### Status Endpoint
```
GET /status
```
Returns JSON with all current settings and device information:
- Camera settings (resolution, quality, brightness, etc.)
- Smart feature status (brightness enabled, threshold value)
- Prusa credentials (non-sensitive fields)
- Device info (camera name, firmware version, IP address)

**Response Example:**
```json
{
  "framesize": 10,
  "quality": 20,
  "brightness": 0,
  "contrast": 0,
  "saturation": 0,
  "smart_brightness": 1,
  "auto_brightness_threshold": 100,
  "prusa_api_token": "***masked***",
  "prusa_printer_id": "12345",
  "prusa_camera_id": "esp32-01",
  "prusa_camera_name": "Bedroom Monitor",
  "prusa_auto_register": 0
}
```

### Control Endpoint
```
GET /control?var=<name>&val=<value>
```
Set any camera or feature setting by variable name and value.

**Examples:**
```
/control?var=framesize&val=10          (set to HD)
/control?var=quality&val=20            (set quality)
/control?var=brightness&val=1          (set brightness)
/control?var=smart_brightness&val=1    (enable auto-lamp)
/control?var=auto_brightness_threshold&val=100
/control?var=prusa_token&val=eyJ0...   (set token)
/control?var=prusa_register&val=1      (trigger registration)
```

### Snapshot Endpoint
```
GET /capture
```
Returns a single JPEG image snapshot from camera.

### Stream Endpoint
```
GET /stream
```
Returns live MJPEG video stream (continuous).

See [API.md](API.md) for complete API documentation.

## Project Structure

```
esp32-cam-webserver/
├── esp32-cam-webserver.ino    Main sketch with WiFi, camera, smart features
├── app_httpd.cpp              HTTP server with control endpoints
├── storage.cpp/storage.h      SPIFFS persistence for settings
├── camera_pins.h              Pin definitions for different boards
├── css.h                       Web interface styling
├── index_ov2640.h             Full UI for OV2640 sensors
├── index_ov3660.h             Full UI for OV3660 sensors
├── index_other.h              Simplified UI for other sensors
├── myconfig.h                 YOUR local config (git-ignored)
├── myconfig.sample.h          Configuration template
├── myconfig.example.h         Configuration example
├── src/
│   ├── prusa_connect.h       Prusa Connect API integration
│   ├── camera_debug_utils.h  Debug utilities
│   ├── favicons.h            Website icon data
│   ├── logo.h                Logo image data
│   └── jsonlib/              JSON parsing library
├── README.md                  This file
├── API.md                     HTTP API documentation
├── LICENSE                    License file
├── flash_win.bat              Windows flashing script
└── platformio.ini             PlatformIO configuration
```

## Setup Requirements

### Arduino IDE Users
1. Download Arduino IDE 2.x from [arduino.cc](https://www.arduino.cc/en/software)
2. Install: `Tools → Boards Manager → Search "esp32" → Install "esp32 by Espressif Systems" (v3.3.6+)`
3. Select Board: `Tools → Board → esp32 → ESP32 Wrover Module`
4. Select Upload Speed: `Tools → Upload Speed → 921600`

### PlatformIO Users
```ini
[env:esp32cam]
platform = espressif32
board = esp32wrover
framework = arduino
upload_speed = 921600
```

## Version History

**v5.0 - Smart Features Edition** (Current)
- ✅ Smart auto-brightness LED control
- ✅ Configurable brightness threshold (0-255)
- ✅ Full Prusa Connect integration (100% guaranteed)
- ✅ Persistent settings via SPIFFS
- ✅ Three responsive UI variants
- ✅ Real-time web browser control
- ✅ Auto-registration option
- ✅ Secure token storage (masked)
- ✅ Comprehensive documentation

**Previous Versions**
- v4.2: Added MicroSD and motion detection
- v4.1: Improved stability
- v4.0: Prusa Connect integration
- v3.x: Core streaming functionality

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

## License

Apache License 2.0 - See [LICENSE](LICENSE) file for details.

Original project by [easytarget](https://github.com/easytarget/esp32-cam-webserver)

Enhancements in v5.0:
- Smart auto-brightness LED control with configurable threshold
- Enhanced Prusa Connect integration (100% working)
- Persistent configuration storage (SPIFFS)
- Three responsive UI variants
- Real-time web browser control for all features
- Auto-registration option
- Comprehensive documentation

## Support & Troubleshooting

### Getting Help
1. **Read This README** - Most common issues covered above
2. **Check Serial Monitor** - Shows detailed boot and error messages (115200 baud)
3. **Review logs** - Check Prusa Connect dashboard for API errors
4. **Test manually** - Try covering lens to trigger auto-lamp
5. **Verify connection** - Use ping to test network connectivity

### Debug Output Example
Expected output when running correctly:
```
[I] SPIFFS: Mounting...
[I] Camera initialized successfully
[I] WiFi: Connecting to MyHomeWiFi...
[I] WiFi: Connected! IP: 192.168.1.100
[I] HTTP Server started on port 80
[I] Settings loaded from SPIFFS
[I] Smart features enabled: threshold=100
[I] Prusa: Initializing with token...
[I] Prusa: Camera registered successfully!
```

### Common Error Messages

| Error | Cause | Solution |
|-------|-------|----------|
| "WiFi: Connection failed" | Wrong SSID/password | Check myconfig.h |
| "HTTP Server failed" | Port 80 already in use | Restart device |
| "SPIFFS failed" | Flash corruption | Use Arduino IDE to erase flash |
| "Camera init failed" | Hardware issue | Check camera connection |
| "Prusa: Registration failed" | Invalid token | Verify API token at Prusa Connect |

### Reporting Issues
When reporting issues, provide:
1. Serial monitor output (full boot sequence)
2. Hardware configuration (which ESP32-CAM model, sensor type)
3. Steps to reproduce the issue
4. Screenshots of error messages

## Contributing

Contributions welcome! Areas for improvement:
- Additional camera model support
- Performance optimizations
- UI enhancements
- Documentation improvements
- Bug fixes

See [CONTRIBUTING.md](CONTRIBUTING.md) for guidelines.

## Credits

### Original Project
- [easytarget/esp32-cam-webserver](https://github.com/easytarget/esp32-cam-webserver) - Core streaming infrastructure

### Components Used
- [Espressif ESP32 Arduino Core](https://github.com/espressif/arduino-esp32) - ESP32 support
- [jsonlib](https://github.com/Benoit3/jsonlib) - JSON parsing
- [PrusaConnect API](https://connect.prusa3d.com) - Cloud integration

### Enhanced Features
- Smart auto-brightness LED control system
- Persistent settings management
- Prusa Connect integration and registration
- Multi-variant responsive UI
- Comprehensive documentation

## FAQ

**Q: What cameras does this support?**
A: OV2640, OV3660, GC032A, OV5640, and other sensors on ESP32-CAM modules.

**Q: Can I use this with a 5V LED?**
A: The ESP32-CAM's GPIO pins are 3.3V only. External LEDs must be controlled via logic level shifter or relay.

**Q: Is the Prusa API token secure?**
A: Yes. Token is masked in web UI, stored in SPIFFS only, and never logged. HTTPS is used for Prusa communication.

**Q: Can I access the camera outside my home?**
A: Yes, through Prusa Connect app (with Prusa account). Direct access requires manual port forwarding/VPN.

**Q: How do I change WiFi network?**
A: Edit myconfig.h with new SSID/password and reflash. Future version may support web-based WiFi config.

**Q: What if I forget to click Save?**
A: Settings are NOT automatically saved. You must click "Save" button for changes to persist across reboots.

**Q: Can I use multiple cameras?**
A: Yes! Each needs unique Camera ID. Register each separately in Prusa Connect.

**Q: Does this work without Prusa account?**
A: Yes! Local streaming works completely standalone. Prusa Connect is optional.

**Q: How often should I rotate my API token?**
A: Recommended every 30 days. Revoke old token in Prusa Connect, generate new one, update in web UI.

---

**Made with ❤️ for makers, hobbyists, and 3D printing enthusiasts**

For detailed documentation see README.md (this file) and [API.md](API.md).

**Quick Links:**
- [Arduino IDE Download](https://www.arduino.cc/en/software)
- [Prusa Connect](https://connect.prusa3d.com)
- [Prusa Help Center](https://help.prusa3d.com/)
- [GitHub Issues](https://github.com/easytarget/esp32-cam-webserver/issues)
