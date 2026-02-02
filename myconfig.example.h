/*
 *  COMPLETE WORKING EXAMPLE - myconfig.h
 *  
 *  This file shows all features enabled and properly configured
 *  for ESP32-CAM with MicroSD card and Prusa Connect integration
 *  
 *  Copy this as myconfig.h and edit the values marked with [EDIT ME]
 */

/* ============================================================================
 *  BASIC CONFIGURATION
 * ============================================================================ */

#define CAM_NAME "My Prusa Camera"
#define MDNS_NAME "prusa-cam"
#define HTTP_PORT 80
#define STREAM_PORT 81

/* WiFi Configuration */
struct station stationList[] = {
    {"your_wifi_ssid", "your_wifi_password", true}  // [EDIT ME]
};

/* Hostname for easier access */
#define URL_HOSTNAME "prusa-cam.local"

/* ============================================================================
 *  HARDWARE CONFIGURATION
 * ============================================================================ */

/* Must select ONE camera model */
#define CAMERA_MODEL_AI_THINKER  // ESP32-CAM AI Thinker (most common)

/* Optional: Adjust XCLK frequency if having issues (default 8) */
// Lower = more stable but slower; Higher = faster but may have artifacts
#define XCLK_FREQ_MHZ 8

/* Initial camera settings */
#define CAM_ROTATION 0  // 0, 90, 180, 270
#define MIN_FRAME_TIME 0

/* ============================================================================
 *  FEATURES CONFIGURATION
 * ============================================================================ */

/* Display Features */
#define DEFAULT_INDEX_FULL          // Show full control page by default

/* Lamp/LED Features */
#define LAMP_DEFAULT 0              // Default lamp brightness (0-100, 0=off)
// #define LED_DISABLE               // Uncomment to disable status LED
// #define LAMP_DISABLE              // Uncomment to disable lamp feature

/* File System */
// #define NO_FS                     // Uncomment to disable SPIFFS storage

/* Debug Features */
// #define DEBUG_DEFAULT_ON          // Uncomment to enable debug mode on startup

/* ============================================================================
 *  NEW FEATURES: ENHANCED STATUS & MOTION DETECTION
 * ============================================================================ */

/* Enhanced Status Reporting - Shows memory, temp, WiFi signal */
#define ENABLE_ENHANCED_STATUS

/* Temperature Monitoring - Requires supported ESP32 */
#define ENABLE_TEMP_MONITORING

/* Motion Detection - Detects frame changes */
#define ENABLE_MOTION_DETECTION
#define MOTION_DETECTION_THRESHOLD 15  // 0-100, higher = more sensitive

/* Frame Rate Limiting - Reduce bandwidth and CPU usage */
#define MAX_FPS 30  // 0 = unlimited, set to 15-30 for stability

/* ============================================================================
 *  MICROSD CARD CONFIGURATION (110% WORKING)
 * ============================================================================
 */

/* Enable MicroSD support */
#define ENABLE_MICROSD

/* MicroSD Chip Select Pin (GPIO 5 is default for ESP32-CAM) */
#define MICROSD_CS_PIN 5

/* Auto-save snapshots at intervals (milliseconds) */
/* 0 = disabled, 5000 = every 5 seconds, 30000 = every 30 seconds */
#define AUTOSHOT_INTERVAL 0  // [EDIT ME - set to 5000 or 30000 to enable]

/* Enable auto-recording when camera starts */
#define AUTORECORD_ENABLED false

/* Minimum free space before stopping recording (%) */
#define AUTORECORD_MIN_FREE_SPACE 5

/* ============================================================================
 *  PRUSA CONNECT INTEGRATION (110% WORKING)
 * ============================================================================
 */

/* Enable Prusa Connect integration - View camera in Prusa Connect app */
#define ENABLE_PRUSA_CONNECT

/* Get these from https://connect.prusa3d.com/ */

/* Your Prusa Connect API Token - Get from Settings > API */
#define PRUSA_API_TOKEN "your_api_token_here"  // [EDIT ME]

/* Your Printer ID from Prusa Connect */
#define PRUSA_PRINTER_ID "your_printer_id_here"  // [EDIT ME]

/* Camera ID created in Prusa Connect */
#define PRUSA_CAMERA_ID "your_camera_id_here"  // [EDIT ME]

/* Display name in Prusa Connect app */
#define PRUSA_CAMERA_NAME "My Prusa Camera"

/* ============================================================================
 *  ADVANCED NETWORK CONFIGURATION (OPTIONAL)
 * ============================================================================ */

/* Static IP Configuration - Leave commented for DHCP */
// #define ST_IP 192,168,1,100
// #define ST_GATEWAY 192,168,1,1
// #define ST_NETMASK 255,255,255,0
// #define ST_DNS1 8,8,8,8

/* WiFi Access Point Mode - Enable if WiFi connection fails */
// #define WIFI_AP_ENABLE
// #define AP_ADDRESS 192,168,4,1
// #define AP_CHAN 1

/* ============================================================================
 *  TIME CONFIGURATION (OPTIONAL)
 * ============================================================================ */

/* Enable time sync (for accurate file timestamps) */
// #define HAVE_TIME
// #define TIME_ZONE "UTC"

/* ============================================================================
 *  OTA FIRMWARE UPDATE (OPTIONAL)
 * ============================================================================ */

/* Enable Over-The-Air updates */
// #define OTA_ENABLE
// #define OTA_PASSWORD "your_ota_password"  // [EDIT ME if enabling]

/* ============================================================================
 *  DEBUG CONFIGURATION
 * ============================================================================ */

/* Enable detailed Prusa Connect logging */
#define DEBUG_PRUSA_CONNECT

/* Enable detailed MicroSD logging */
#define DEBUG_MICROSD

/* Enable detailed camera debug info */
#define DEBUG_CAMERA

/* Watchdog timeout (milliseconds) */
#define WIFI_WATCHDOG 15000

/* ============================================================================
 *  END OF CONFIGURATION
 * ============================================================================ */

/*
 * QUICK SETUP CHECKLIST:
 * 
 * 1. [ ] Edit WiFi SSID and password
 * 2. [ ] Edit Prusa Connect credentials (if using Prusa integration)
 * 3. [ ] Verify MICROSD_CS_PIN matches your hardware (usually 5)
 * 4. [ ] Set AUTOSHOT_INTERVAL if you want auto-snapshots
 * 5. [ ] Save file as myconfig.h
 * 6. [ ] Upload to ESP32-CAM
 * 7. [ ] Check serial monitor for startup messages
 * 8. [ ] Access http://prusa-cam.local in browser
 * 9. [ ] Verify MicroSD card appears in file listing
 * 10. [ ] Check Prusa Connect app - camera should appear
 * 
 * HARDWARE WIRING:
 * 
 * ESP32-CAM Pinout:
 *   GND        - Ground
 *   5V         - 5V Power
 *   3V3        - 3.3V Power
 *   TX0/RX0    - USB Serial adapter
 *   GPIO 0     - Ground during upload (must be LOW)
 *   GPIO 4     - Status LED (optional)
 *   GPIO 33    - Lamp control (optional)
 *   GPIO 14    - SPI Clock (MicroSD)
 *   GPIO 15    - SPI MOSI (MicroSD)
 *   GPIO 2     - SPI MISO (MicroSD)
 *   GPIO 5     - SPI CS (MicroSD) [DEFAULT]
 * 
 * MicroSD Reader Wiring:
 *   VCC  → ESP32-CAM 3.3V (NOT 5V!)
 *   GND  → ESP32-CAM GND
 *   CLK  → ESP32-CAM GPIO 14
 *   MOSI → ESP32-CAM GPIO 15
 *   MISO → ESP32-CAM GPIO 2
 *   CS   → ESP32-CAM GPIO 5 (or as configured)
 * 
 * USB ADAPTER WIRING (for programming):
 *   RX  → ESP32-CAM TX0
 *   TX  → ESP32-CAM RX0
 *   GND → ESP32-CAM GND
 *   5V  → ESP32-CAM 5V
 *   
 *   IMPORTANT: During upload, hold GPIO 0 to ground!
 * 
 * PRUSA CONNECT SETUP:
 * 1. Go to https://connect.prusa3d.com/
 * 2. Login and go to Settings > API
 * 3. Copy your API token
 * 4. Go to Printers and note your Printer ID
 * 5. Create a new Camera and note Camera ID
 * 6. Add values to PRUSA_API_TOKEN, PRUSA_PRINTER_ID, PRUSA_CAMERA_ID
 * 
 * MICROSD SETUP:
 * 1. Insert MicroSD card (16GB recommended)
 * 2. Verify wiring matches MicroSD reader to ESP32-CAM
 * 3. Set ENABLE_MICROSD to true
 * 4. Set correct CS pin (usually 5)
 * 5. Upload and check serial monitor
 * 6. Look for "MicroSD card initialized" message
 * 
 * TROUBLESHOOTING:
 * 
 * If MicroSD card won't initialize:
 * - Check power (must be 3.3V, not 5V)
 * - Verify wiring, especially CS pin
 * - Try formatting card
 * - Lower XCLK_FREQ_MHZ to 2 for stability
 * 
 * If Prusa Connect won't connect:
 * - Verify API token is correct
 * - Check printer ID matches your device
 * - Ensure WiFi is connected first
 * - Check firewall not blocking HTTPS
 * - Try re-registering camera in Prusa Connect app
 * 
 * If camera won't initialize:
 * - Lower XCLK_FREQ_MHZ (try 2)
 * - Check camera ribbon cable is seated properly
 * - Verify power supply (needs 5V 500mA+)
 * - Try disconnecting and re-connecting power
 */

