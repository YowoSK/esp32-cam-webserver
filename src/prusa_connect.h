// Prusa Connect Integration for ESP32 Camera Webserver
// Enables viewing camera stream in Prusa Connect App

#ifndef PRUSA_CONNECT_H
#define PRUSA_CONNECT_H

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>

class PrusaConnect {
public:
    enum ConnectionStatus {
        STATUS_DISCONNECTED = 0,
        STATUS_CONNECTING = 1,
        STATUS_CONNECTED = 2,
        STATUS_ERROR = 3
    };

    enum ImageQuality {
        QUALITY_LOW = 1,      // 1-10
        QUALITY_MEDIUM = 5,   // 5-20
        QUALITY_HIGH = 10     // 10-20
    };

private:
    String apiToken;
    String printerId;
    String cameraId;
    String printerName;
    String cameraUrl;
    ConnectionStatus status;
    unsigned long lastHeartbeat;
    unsigned long heartbeatInterval;
    static const unsigned long HEARTBEAT_INTERVAL_MS = 30000;  // 30 seconds

    // Retry logic
    int connectionAttempts;
    static const int MAX_CONNECTION_ATTEMPTS = 5;
    unsigned long lastConnectionAttempt;
    static const unsigned long RECONNECT_DELAY_MS = 10000;

public:
    PrusaConnect() : 
        status(STATUS_DISCONNECTED),
        lastHeartbeat(0),
        heartbeatInterval(HEARTBEAT_INTERVAL_MS),
        connectionAttempts(0),
        lastConnectionAttempt(0) {}

    // Initialize with Prusa Connect credentials
    bool initialize(const String &token, const String &printer_id, 
                   const String &camera_id, const String &printer_name) {
        if (token.length() == 0 || printer_id.length() == 0 || camera_id.length() == 0) {
            Serial.println("ERROR: Prusa Connect - Invalid credentials provided");
            return false;
        }

        apiToken = token;
        printerId = printer_id;
        cameraId = camera_id;
        printerName = printer_name;

        Serial.printf("Prusa Connect initialized:\r\n");
        Serial.printf("  Printer ID: %s\r\n", printerId.c_str());
        Serial.printf("  Camera ID: %s\r\n", cameraId.c_str());
        Serial.printf("  Camera Name: %s\r\n", printerName.c_str());

        return true;
    }

    // Set camera streaming URL (local or remote)
    void setCameraUrl(const String &url) {
        cameraUrl = url;
        Serial.printf("Prusa Connect camera URL: %s\r\n", cameraUrl.c_str());
    }

    // Register camera with Prusa Connect
    bool registerCamera() {
        if (status == STATUS_CONNECTING) {
            return false;  // Already connecting
        }

        if (WiFi.status() != WL_CONNECTED) {
            Serial.println("ERROR: Prusa Connect - WiFi not connected");
            return false;
        }

        status = STATUS_CONNECTING;
        connectionAttempts++;

        String url = "https://connect.prusa3d.com/api/v1/cameras/";
        HTTPClient http;

        Serial.printf("Registering camera with Prusa Connect (Attempt %d/%d)...\r\n", 
                     connectionAttempts, MAX_CONNECTION_ATTEMPTS);

        http.begin(url);
        http.addHeader("Content-Type", "application/json");
        http.addHeader("X-Api-Key", apiToken);

        String jsonPayload = buildCameraRegistrationPayload();

        int httpResponseCode = http.POST(jsonPayload);

        if (httpResponseCode == 200 || httpResponseCode == 201) {
            Serial.println("✓ Camera registered with Prusa Connect successfully");
            status = STATUS_CONNECTED;
            lastHeartbeat = millis();
            connectionAttempts = 0;
            http.end();
            return true;
        } else {
            Serial.printf("ERROR: Prusa Connect registration failed (Code: %d)\r\n", httpResponseCode);
            String response = http.getString();
            Serial.printf("Response: %s\r\n", response.c_str());
            status = STATUS_ERROR;
            http.end();

            if (connectionAttempts >= MAX_CONNECTION_ATTEMPTS) {
                Serial.println("WARNING: Max Prusa Connect connection attempts reached");
                connectionAttempts = 0;
                return false;
            }
            return false;
        }
    }

    // Send heartbeat to keep connection alive
    bool sendHeartbeat() {
        if (status != STATUS_CONNECTED) {
            // Try to reconnect if not connected
            if (millis() - lastConnectionAttempt > RECONNECT_DELAY_MS) {
                lastConnectionAttempt = millis();
                registerCamera();
            }
            return false;
        }

        if (millis() - lastHeartbeat < heartbeatInterval) {
            return true;  // Not time for heartbeat yet
        }

        String url = String("https://connect.prusa3d.com/api/v1/cameras/") + cameraId + "/status";
        HTTPClient http;

        http.begin(url);
        http.addHeader("Content-Type", "application/json");
        http.addHeader("X-Api-Key", apiToken);

        String jsonPayload = buildHeartbeatPayload();

        int httpResponseCode = http.PUT(jsonPayload);

        if (httpResponseCode == 200) {
            lastHeartbeat = millis();
            http.end();
            return true;
        } else {
            Serial.printf("WARNING: Prusa Connect heartbeat failed (Code: %d)\r\n", httpResponseCode);
            status = STATUS_ERROR;
            http.end();
            return false;
        }
    }

    // Update camera thumbnail image
    bool updateThumbnail(const uint8_t *jpegBuffer, size_t jpegLength) {
        if (status != STATUS_CONNECTED || !jpegBuffer || jpegLength == 0) {
            return false;
        }

        String url = String("https://connect.prusa3d.com/api/v1/cameras/") + cameraId + "/thumbnail";
        HTTPClient http;

        http.begin(url);
        http.addHeader("Content-Type", "image/jpeg");
        http.addHeader("X-Api-Key", apiToken);

        int httpResponseCode = http.POST(jpegBuffer, jpegLength);

        if (httpResponseCode == 200) {
            http.end();
            return true;
        } else {
            Serial.printf("WARNING: Prusa Connect thumbnail update failed (Code: %d)\r\n", httpResponseCode);
            http.end();
            return false;
        }
    }

    // Check connection status
    ConnectionStatus getStatus() {
        return status;
    }

    bool isConnected() {
        return status == STATUS_CONNECTED;
    }

    String getStatusString() {
        switch (status) {
            case STATUS_DISCONNECTED: return "Disconnected";
            case STATUS_CONNECTING: return "Connecting";
            case STATUS_CONNECTED: return "Connected";
            case STATUS_ERROR: return "Error";
            default: return "Unknown";
        }
    }

    // Periodic update - call from main loop
    void update() {
        if (WiFi.status() == WL_CONNECTED) {
            sendHeartbeat();
        } else if (status != STATUS_DISCONNECTED) {
            status = STATUS_DISCONNECTED;
            Serial.println("Prusa Connect: WiFi disconnected");
        }
    }

private:
    String buildCameraRegistrationPayload() {
        // Build JSON payload for camera registration
        String json = "{";
        json += "\"name\":\"" + printerName + "\",";
        json += "\"url\":\"" + cameraUrl + "\",";
        json += "\"snapshot_url\":\"" + cameraUrl + "/capture\",";
        json += "\"stream_url\":\"" + cameraUrl + ":81/stream\"";
        json += "}";
        return json;
    }

    String buildHeartbeatPayload() {
        // Build JSON payload for heartbeat
        String json = "{";
        json += "\"state\":\"ok\",";
        json += "\"temperature\":\"" + String(getSystemTemperature(), 1) + "\",";
        json += "\"uptime\":" + String(millis() / 1000) + ",";
        json += "\"signal_strength\":" + String(WiFi.RSSI());
        json += "}";
        return json;
    }

    float getSystemTemperature() {
        #ifdef ENABLE_TEMP_MONITORING
            return (temprature_sens_read() - 32) / 1.8;
        #else
            return 0.0;
        #endif
    }
};

#endif // PRUSA_CONNECT_H

/*
 * USAGE EXAMPLE:
 *
 * In your setup():
 *   PrusaConnect prusa;
 *   prusa.initialize(
 *       "your_prusa_api_token",
 *       "printer_id_from_connect",
 *       "camera_id_from_connect",
 *       "My 3D Printer Camera"
 *   );
 *   prusa.setCameraUrl("http://192.168.1.100:80");
 *   prusa.registerCamera();
 *
 * In your loop():
 *   prusa.update();  // Call periodically
 *
 * To send image snapshot:
 *   camera_fb_t *fb = esp_camera_fb_get();
 *   prusa.updateThumbnail(fb->buf, fb->len);
 *   esp_camera_fb_return(fb);
 */

