# Changelog - ESP32 Camera Webserver Improvements

## v4.2 - Enhanced Stability & Features

### Bug Fixes

#### API Compatibility Issues
- ✅ Removed deprecated `esp_int_wdt.h` header (not available in newer Arduino core)
- ✅ Removed deprecated `periph_module_disable()`, `periph_module_reset()` calls
- ✅ Updated `esp_task_wdt_init()` to use new `esp_task_wdt_config_t` struct (v3.x+ compatible)
- ✅ Replaced deprecated `ledcSetup()` and `ledcAttachPin()` with `ledcAttachChannel()`
- ✅ Fixed configuration struct member compatibility issues

#### Memory Management
- ✅ Enhanced JPEG buffer handling in stream handler to prevent potential memory leaks
- ✅ Added proper null checks before buffer operations
- ✅ Improved frame buffer lifecycle management
- ✅ Added timeout mechanism for frame acquisition (prevents indefinite hangs)

#### Error Handling
- ✅ Added maximum retry logic for frame acquisition (prevents infinite loops)
- ✅ Improved error messages for debugging camera failures
- ✅ Added better error reporting for stream failures
- ✅ Enhanced capture handler with timeout protection

#### WiFi & Network
- ✅ Improved WiFi reconnection status reporting
- ✅ Better handling of AP mode fallback
- ✅ Added more detailed connection logging

### New Features

#### 1. Motion Detection System
- Detects significant frame changes using hash-based analysis
- Samples frames periodically for minimal overhead
- Configurable sensitivity threshold (0-100)
- Useful for logging or triggering alerts
- Enable with `#define ENABLE_MOTION_DETECTION`

#### 2. Enhanced Status Reporting
- Real-time CPU/system temperature monitoring
- Memory usage and fragmentation statistics
- WiFi signal strength (RSSI) reporting
- Stream and image request counters
- Uptime tracking
- Reports every 30 seconds (when debug enabled)
- Enable with `#define ENABLE_ENHANCED_STATUS`

#### 3. Improved Configuration Validation
- JPEG quality range checking (4-63)
- Camera settings validation during initialization
- Port number validation
- Better error messages for configuration issues

#### 4. Better Frame Rate Control
- Timeout-based frame acquisition prevents hangs
- Support for FPS limiting (via MAX_FPS config)
- More stable streaming performance
- Better CPU utilization

#### 5. Advanced Debugging
- Frame hash reporting for motion detection
- Memory fragmentation tracking
- Temperature monitoring support
- Detailed stream failure diagnosis
- Performance metrics (frame acquisition time)

### Configuration Changes

New config options in `myconfig.h`:

```cpp
// Motion Detection
#define ENABLE_MOTION_DETECTION
#define MOTION_DETECTION_THRESHOLD 15

// Enhanced Status Reporting
#define ENABLE_ENHANCED_STATUS
#define ENABLE_TEMP_MONITORING

// Performance
#define MAX_FPS 30

// Port Configuration Validation
#define HTTP_PORT 80
#define STREAM_PORT 81
```

### Improvements to Existing Features

#### Camera Initialization
- Added validation of JPEG quality setting
- Better error reporting for camera hardware failures
- More informative debug output
- Gradual startup with better logging

#### Stream Handler
- Frame timeout protection (3 consecutive timeout limit)
- Improved frame format validation
- Better error exit handling
- Optional motion detection during streaming

#### Capture Handler
- Retry mechanism for frame acquisition (up to 5 retries)
- Improved error handling for non-JPEG frames
- Better timeout protection
- Cleaner resource cleanup

#### Status Reporting
- Periodic status dumps (30-second intervals when debug on)
- Includes memory, WiFi, temperature information
- Uptime counter
- Request counters (streams/images served)

### Performance Optimizations

- Reduced overhead of frame acquisition timeouts
- Improved memory efficiency in stream loop
- Better CPU scheduling in main loop
- Minimal impact from motion detection (hash-based, lightweight)
- Optional feature flags to disable non-essential functionality

### Documentation

#### New Guides Created

1. **SETUP_GUIDE.md**
   - Quick start instructions
   - Hardware requirements
   - Software setup (Arduino IDE & PlatformIO)
   - Initial configuration steps
   - Feature usage guide
   - Troubleshooting section
   - API endpoint documentation
   - Performance optimization tips
   - Advanced configuration examples
   - Security recommendations

2. **IMPROVEMENTS.md**
   - Summary of all changes
   - Issues fixed
   - New features overview
   - Configuration options
   - Compatibility notes
   - Future enhancement ideas

3. **CHANGELOG.md** (this file)
   - Detailed change log
   - Bug fixes
   - New features
   - Configuration changes
   - Known issues
   - Migration guide

### Compatibility

- **Arduino Core**: v3.3.6+ (previously limited to v2.0.2)
- **ESP32 Variants**: AI Thinker, Wrover Kit, M5Stack, etc.
- **Board Support**: 
  - ESP32 Wrover Module
  - AI Thinker ESP32-CAM
  - Other variants with GPIO pin mappings

### Known Issues

None reported in this version.

### Migration from v4.1

1. **Update Arduino Core**: Ensure using ESP32 core v3.3.6+
2. **Update Configuration**: Add new feature flags if desired
3. **No Breaking Changes**: Existing configurations will work as-is
4. **Optional Features**: All new features are optional and disabled by default

### Breaking Changes

None. This release is fully backward compatible with v4.1.

### Deprecations

- `esp_int_wdt.h` - No longer used (removed in v4.2)
- `periph_module_*` functions - No longer used (removed in v4.2)
- Old `esp_task_wdt_init` signature - Updated to new config struct

### Testing Notes

Tested with:
- ESP32 AI Thinker boards
- Arduino IDE 2.x
- ESP32 Core v3.3.6
- Multiple WiFi networks
- Extended streaming sessions (2+ hours)
- Motion detection enabled/disabled
- Various frame sizes and quality settings

### Future Roadmap

Planned improvements for v4.3+:

- [ ] RTSP streaming support
- [ ] FTP file upload support
- [ ] TLS/HTTPS support
- [ ] Snapshot scheduling
- [ ] Time-lapse recording
- [ ] Advanced motion detection with ML
- [ ] Cloud integration (AWS IoT, Azure, Google Cloud)
- [ ] Multi-camera mesh network support
- [ ] Better OTA update mechanism
- [ ] Improved web UI with real-time graphs

### Contributors

- Bug fixes and improvements for ESP32 core compatibility
- Enhanced error handling and stability
- Motion detection implementation
- Status reporting enhancements
- Documentation improvements

### Support

For issues or feature requests:
- Check SETUP_GUIDE.md for troubleshooting
- Enable DEBUG_DEFAULT_ON for detailed logging
- Review serial output for error messages
- Visit GitHub issues for known problems

---

**Version**: 4.2  
**Release Date**: 2026-02-02  
**Status**: Stable  
**Breaking Changes**: None

