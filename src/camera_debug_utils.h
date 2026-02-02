// Advanced Debugging Utilities for ESP32 Camera Webserver
// Add to your project for enhanced troubleshooting capabilities

#ifndef CAMERA_DEBUG_UTILS_H
#define CAMERA_DEBUG_UTILS_H

#include <Arduino.h>
#include <esp_camera.h>
#include <esp_heap_caps.h>

class CameraDebugger {
public:
    // Enum for different diagnostic modes
    enum DiagnosticMode {
        MODE_MINIMAL,      // Only critical errors
        MODE_NORMAL,       // Standard debug output
        MODE_VERBOSE,      // Detailed logging
        MODE_PERFORMANCE   // Frame timing and resource usage
    };

private:
    static DiagnosticMode currentMode;
    static unsigned long lastDiagnosticTime;
    static const unsigned long DIAGNOSTIC_INTERVAL = 5000;  // 5 seconds

public:
    // Initialize debugger
    static void begin(DiagnosticMode mode = MODE_NORMAL) {
        currentMode = mode;
        Serial.println("\r\n=== Camera Debugger Initialized ===");
        printMode();
    }

    // Print current debug mode
    static void printMode() {
        Serial.print("Debug Mode: ");
        switch (currentMode) {
            case MODE_MINIMAL:    Serial.println("MINIMAL"); break;
            case MODE_NORMAL:     Serial.println("NORMAL"); break;
            case MODE_VERBOSE:    Serial.println("VERBOSE"); break;
            case MODE_PERFORMANCE: Serial.println("PERFORMANCE"); break;
            default:              Serial.println("UNKNOWN");
        }
    }

    // Change debug mode
    static void setMode(DiagnosticMode mode) {
        currentMode = mode;
        Serial.print("Debug mode changed to: ");
        printMode();
    }

    // Cyclic diagnostic output
    static void diagnosticCheck() {
        if (millis() - lastDiagnosticTime < DIAGNOSTIC_INTERVAL) {
            return;
        }
        lastDiagnosticTime = millis();

        switch (currentMode) {
            case MODE_MINIMAL:
                // Only print critical info
                break;
            case MODE_NORMAL:
                printBasicDiagnostics();
                break;
            case MODE_VERBOSE:
                printVerboseDiagnostics();
                break;
            case MODE_PERFORMANCE:
                printPerformanceDiagnostics();
                break;
        }
    }

    // Print detailed frame information
    static void printFrameInfo(camera_fb_t *fb) {
        if (!fb) {
            Serial.println("Frame Info: NULL frame buffer");
            return;
        }

        Serial.printf("Frame Info:\r\n");
        Serial.printf("  Format: %s\r\n", getPixelFormatString(fb->format));
        Serial.printf("  Size: %u bytes\r\n", fb->len);
        Serial.printf("  Timestamp: %u\r\n", fb->timestamp.tv_sec);
        Serial.printf("  Width: %u, Height: %u\r\n", fb->width, fb->height);
    }

    // Print memory diagnostics
    static void printMemoryDiagnostics() {
        uint32_t free_heap = ESP.getFreeHeap();
        uint32_t heap_size = ESP.getHeapSize();
        uint32_t min_free = ESP.getMinFreeHeap();
        
        Serial.printf("Memory Diagnostics:\r\n");
        Serial.printf("  Total Heap: %u bytes\r\n", heap_size);
        Serial.printf("  Free Heap: %u bytes (%.1f%%)\r\n", 
            free_heap, (float)free_heap / heap_size * 100);
        Serial.printf("  Minimum Free: %u bytes\r\n", min_free);
        size_t largest_free = heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);
        Serial.printf("  Largest free block: %u bytes\r\n", (unsigned int)largest_free);
    }

    // Print WiFi diagnostics
    static void printWiFiDiagnostics() {
        wl_status_t status = WiFi.status();
        Serial.printf("WiFi Diagnostics:\r\n");
        Serial.printf("  Status: %s\r\n", getWiFiStatusString(status));
        
        if (status == WL_CONNECTED) {
            Serial.printf("  SSID: %s\r\n", WiFi.SSID().c_str());
            Serial.printf("  RSSI: %d dBm\r\n", WiFi.RSSI());
            Serial.printf("  IP: %s\r\n", WiFi.localIP().toString().c_str());
            Serial.printf("  Gateway: %s\r\n", WiFi.gatewayIP().toString().c_str());
            Serial.printf("  DNS: %s\r\n", WiFi.dnsIP().toString().c_str());
        }
    }

    // Print camera diagnostics
    static void printCameraDiagnostics() {
        sensor_t *s = esp_camera_sensor_get();
        if (!s) {
            Serial.println("Camera: NOT INITIALIZED");
            return;
        }

        Serial.printf("Camera Diagnostics:\r\n");
        Serial.printf("  PID: 0x%X\r\n", s->id.PID);
        Serial.printf("  Ver: 0x%X\r\n", s->id.VER);
        Serial.printf("  Gain: %d\r\n", s->status.gain);
        Serial.printf("  Exposure: %d\r\n", s->status.exposure);
        Serial.printf("  Quality: %d\r\n", s->status.quality);
        Serial.printf("  Frame Size: %d\r\n", s->status.framesize);
    }

    // Get pixel format string
    static const char* getPixelFormatString(pixformat_t format) {
        switch (format) {
            case PIXFORMAT_RGB565:    return "RGB565";
            case PIXFORMAT_YUV422:    return "YUV422";
            case PIXFORMAT_YUV420:    return "YUV420";
            case PIXFORMAT_GRAYSCALE: return "GRAYSCALE";
            case PIXFORMAT_JPEG:      return "JPEG";
            case PIXFORMAT_RGB888:    return "RGB888";
            case PIXFORMAT_RAW:       return "RAW";
            case PIXFORMAT_RGB444:    return "RGB444";
            case PIXFORMAT_RGB555:    return "RGB555";
            default:                  return "UNKNOWN";
        }
    }

    // Get WiFi status string
    static const char* getWiFiStatusString(wl_status_t status) {
        switch (status) {
            case WL_IDLE_STATUS:       return "IDLE";
            case WL_NO_SSID_AVAIL:     return "NO_SSID";
            case WL_SCAN_COMPLETED:    return "SCAN_COMPLETED";
            case WL_CONNECTED:         return "CONNECTED";
            case WL_CONNECT_FAILED:    return "CONNECT_FAILED";
            case WL_CONNECTION_LOST:   return "CONNECTION_LOST";
            case WL_DISCONNECTED:      return "DISCONNECTED";
            default:                   return "UNKNOWN";
        }
    }

private:
    // Print basic diagnostics
    static void printBasicDiagnostics() {
        Serial.printf("[%lu] Heap: %u bytes free\r\n", 
            millis(), ESP.getFreeHeap());
    }

    // Print verbose diagnostics
    static void printVerboseDiagnostics() {
        Serial.println("\r\n=== Verbose Diagnostics ===");
        printMemoryDiagnostics();
        Serial.println();
        printWiFiDiagnostics();
        Serial.println();
        printCameraDiagnostics();
        Serial.println("===========================\r\n");
    }

    // Print performance diagnostics
    static void printPerformanceDiagnostics() {
        static unsigned long lastCheck = 0;
        static uint32_t lastFreeHeap = 0;
        
        uint32_t currentFree = ESP.getFreeHeap();
        unsigned long now = millis();
        unsigned long deltaTime = now - lastCheck;
        int32_t heapDelta = (int32_t)currentFree - (int32_t)lastFreeHeap;
        
        if (lastCheck > 0) {
            Serial.printf("[%lu] Heap: %u bytes, Delta: %+d bytes/%.1fs\r\n",
                now, currentFree, heapDelta, deltaTime / 1000.0f);
        }
        
        lastCheck = now;
        lastFreeHeap = currentFree;
    }
};

// Initialize static members
CameraDebugger::DiagnosticMode CameraDebugger::currentMode = CameraDebugger::MODE_NORMAL;
unsigned long CameraDebugger::lastDiagnosticTime = 0;

#endif // CAMERA_DEBUG_UTILS_H

/*
 * USAGE EXAMPLE:
 * 
 * In your setup():
 *   CameraDebugger::begin(CameraDebugger::MODE_VERBOSE);
 * 
 * In your loop():
 *   CameraDebugger::diagnosticCheck();
 * 
 * For frame debugging:
 *   camera_fb_t *fb = esp_camera_fb_get();
 *   CameraDebugger::printFrameInfo(fb);
 * 
 * To change mode dynamically:
 *   CameraDebugger::setMode(CameraDebugger::MODE_PERFORMANCE);
 */

