// Enhanced MicroSD Card Support for ESP32 Camera Webserver
// Includes snapshot saving, time-lapse, and video recording capabilities

#ifndef MICROSD_MANAGER_H
#define MICROSD_MANAGER_H

#include <Arduino.h>
#include <SD.h>
#include <SPI.h>
#include <FS.h>

class MicroSDManager {
public:
    enum SDStatus {
        SD_NOT_INITIALIZED = 0,
        SD_INITIALIZING = 1,
        SD_READY = 2,
        SD_ERROR = 3,
        SD_FULL = 4
    };

    enum RecordingStatus {
        RECORDING_STOPPED = 0,
        RECORDING_ACTIVE = 1,
        RECORDING_PAUSED = 2
    };

private:
    SDStatus status;
    uint64_t totalSpace;
    uint64_t freeSpace;
    unsigned long lastUpdateTime;
    static const unsigned long SPACE_UPDATE_INTERVAL = 60000;  // Update every 60 seconds

    // Recording variables
    RecordingStatus recordingStatus;
    String recordingFilename;
    File recordingFile;
    unsigned long recordingStartTime;
    unsigned long lastFrameTime;
    static const unsigned long MIN_FRAME_INTERVAL = 100;  // Minimum 100ms between frames

    // Directory structure
    const char* SNAPSHOTS_DIR = "/snapshots";
    const char* TIMELAPSE_DIR = "/timelapse";
    const char* RECORDINGS_DIR = "/recordings";
    const char* LOGS_DIR = "/logs";

public:
    MicroSDManager() : 
        status(SD_NOT_INITIALIZED),
        totalSpace(0),
        freeSpace(0),
        lastUpdateTime(0),
        recordingStatus(RECORDING_STOPPED),
        recordingStartTime(0),
        lastFrameTime(0) {}

    // Initialize SD card with specific CS pin (default GPIO 5 for ESP32-CAM)
    bool initialize(uint8_t cs_pin = 5) {
        if (status == SD_READY) {
            return true;  // Already initialized
        }

        status = SD_INITIALIZING;
        Serial.println("Initializing MicroSD card...");

        if (!SD.begin(cs_pin, SPI, 27000000)) {
            Serial.println("ERROR: MicroSD card failed to initialize");
            Serial.println("Check: Chip Select pin, card inserted, contacts clean");
            status = SD_ERROR;
            return false;
        }

        // Verify card is readable
        uint8_t cardType = SD.cardType();
        if (cardType == CARD_NONE) {
            Serial.println("ERROR: No MicroSD card detected");
            status = SD_ERROR;
            return false;
        }

        Serial.print("MicroSD Card Type: ");
        switch (cardType) {
            case CARD_MMC:  Serial.println("MMC"); break;
            case CARD_SD:   Serial.println("SDSC"); break;
            case CARD_SDHC: Serial.println("SDHC"); break;
            case CARD_UNKNOWN: Serial.println("Unknown"); break;
        }

        // Get card size
        totalSpace = SD.cardSize() / (1024 * 1024);  // Convert to MB
        Serial.printf("MicroSD Card Size: %lluMB\r\n", totalSpace);

        // Create directory structure
        createDirectories();

        // Update space information
        updateSpaceInfo();

        status = SD_READY;
        Serial.println("✓ MicroSD card initialized successfully");
        return true;
    }

    // Check space and update status
    bool updateSpaceInfo() {
        if (status != SD_READY) {
            return false;
        }

        if (millis() - lastUpdateTime < SPACE_UPDATE_INTERVAL) {
            return true;  // Don't update too frequently
        }

        lastUpdateTime = millis();

        // Get available space
        uint64_t totalBytes = SD.totalBytes();
        uint64_t usedBytes = SD.usedBytes();
        freeSpace = (totalBytes - usedBytes) / (1024 * 1024);  // Convert to MB

        uint8_t percentUsed = (usedBytes * 100) / totalBytes;

        if (percentUsed > 95) {
            status = SD_FULL;
            Serial.printf("WARNING: MicroSD card nearly full (%u%%)\r\n", percentUsed);
            return false;
        }

        status = SD_READY;
        return true;
    }

    // Save snapshot image
    bool saveSnapshot(const uint8_t *jpegBuffer, size_t jpegLength) {
        if (status != SD_READY || !jpegBuffer || jpegLength == 0) {
            Serial.println("ERROR: Cannot save snapshot - SD not ready or invalid buffer");
            return false;
        }

        // Create filename with timestamp
        String filename = String(SNAPSHOTS_DIR) + "/snapshot_";
        filename += String(getTimestamp());
        filename += ".jpg";

        if (!writeFile(filename, jpegBuffer, jpegLength)) {
            Serial.printf("ERROR: Failed to save snapshot: %s\r\n", filename.c_str());
            return false;
        }

        Serial.printf("✓ Snapshot saved: %s\r\n", filename.c_str());
        updateSpaceInfo();
        return true;
    }

    // Start recording video stream
    bool startRecording(const String &customName = "") {
        if (status != SD_READY) {
            Serial.println("ERROR: Cannot start recording - SD not ready");
            return false;
        }

        if (recordingStatus == RECORDING_ACTIVE) {
            Serial.println("WARNING: Recording already active");
            return false;
        }

        // Create filename
        if (customName.length() > 0) {
            recordingFilename = String(RECORDINGS_DIR) + "/" + customName + ".mjpeg";
        } else {
            recordingFilename = String(RECORDINGS_DIR) + "/recording_";
            recordingFilename += String(getTimestamp());
            recordingFilename += ".mjpeg";
        }

        // Open recording file
        recordingFile = SD.open(recordingFilename.c_str(), FILE_WRITE);
        if (!recordingFile) {
            Serial.printf("ERROR: Failed to open recording file: %s\r\n", recordingFilename.c_str());
            return false;
        }

        recordingStatus = RECORDING_ACTIVE;
        recordingStartTime = millis();
        lastFrameTime = recordingStartTime;

        Serial.printf("✓ Recording started: %s\r\n", recordingFilename.c_str());
        return true;
    }

    // Add frame to recording
    bool recordFrame(const uint8_t *jpegBuffer, size_t jpegLength) {
        if (recordingStatus != RECORDING_ACTIVE || !jpegBuffer || jpegLength == 0) {
            return false;
        }

        // Enforce minimum frame interval
        if (millis() - lastFrameTime < MIN_FRAME_INTERVAL) {
            return true;  // Skip frame but don't error
        }

        lastFrameTime = millis();

        // Check space before writing
        if (freeSpace < 10) {  // Less than 10MB free
            Serial.println("ERROR: MicroSD card running out of space, stopping recording");
            stopRecording();
            status = SD_FULL;
            return false;
        }

        // Write MJPEG frame header
        size_t written = recordingFile.write(jpegBuffer, jpegLength);
        recordingFile.flush();

        if (written != jpegLength) {
            Serial.println("ERROR: Failed to write frame to recording file");
            stopRecording();
            return false;
        }

        return true;
    }

    // Stop recording
    bool stopRecording() {
        if (recordingStatus == RECORDING_STOPPED) {
            return true;
        }

        if (recordingFile) {
            recordingFile.close();
        }

        unsigned long recordingDuration = millis() - recordingStartTime;
        recordingStatus = RECORDING_STOPPED;

        Serial.printf("✓ Recording stopped: %s (Duration: %lums)\r\n", 
                     recordingFilename.c_str(), recordingDuration);

        updateSpaceInfo();
        return true;
    }

    // Create time-lapse image (save at intervals)
    bool saveTimeLapseFrame(const uint8_t *jpegBuffer, size_t jpegLength, uint32_t frameNumber) {
        if (status != SD_READY || !jpegBuffer || jpegLength == 0) {
            return false;
        }

        String filename = String(TIMELAPSE_DIR) + "/frame_";
        filename += String(frameNumber, 6);
        filename += ".jpg";

        if (!writeFile(filename, jpegBuffer, jpegLength)) {
            Serial.printf("ERROR: Failed to save time-lapse frame: %s\r\n", filename.c_str());
            return false;
        }

        if (frameNumber % 10 == 0) {  // Log every 10 frames
            Serial.printf("✓ Time-lapse frame %u saved\r\n", frameNumber);
        }

        updateSpaceInfo();
        return true;
    }

    // Save debug log
    bool writeLog(const String &logMessage) {
        if (status != SD_READY) {
            return false;
        }

        String filename = String(LOGS_DIR) + "/camera_log.txt";
        String timestamp = getTimestampFormatted();
        String message = timestamp + " - " + logMessage + "\r\n";

        File logFile = SD.open(filename.c_str(), FILE_APPEND);
        if (!logFile) {
            return false;
        }

        logFile.print(message.c_str());
        logFile.close();
        return true;
    }

    // List files in directory
    void listDirectory(const char *dirPath, int maxFiles = 10) {
        if (status != SD_READY) {
            Serial.println("ERROR: SD card not ready");
            return;
        }

        File dir = SD.open(dirPath);
        if (!dir) {
            Serial.printf("ERROR: Cannot open directory: %s\r\n", dirPath);
            return;
        }

        Serial.printf("Files in %s:\r\n", dirPath);
        int count = 0;
        while (true) {
            File entry = dir.openNextFile();
            if (!entry) break;
            if (count >= maxFiles) {
                Serial.printf("  ... and %d more files\r\n", 
                             countFilesInDirectory(dirPath) - maxFiles);
                break;
            }
            Serial.printf("  %s - %lu bytes\r\n", entry.name(), entry.size());
            entry.close();
            count++;
        }
        dir.close();
    }

    // Get status information
    SDStatus getStatus() {
        return status;
    }

    String getStatusString() {
        switch (status) {
            case SD_NOT_INITIALIZED: return "Not Initialized";
            case SD_INITIALIZING: return "Initializing";
            case SD_READY: return "Ready";
            case SD_ERROR: return "Error";
            case SD_FULL: return "Full";
            default: return "Unknown";
        }
    }

    uint64_t getFreeSpace() {
        return freeSpace;
    }

    uint64_t getTotalSpace() {
        return totalSpace;
    }

    uint8_t getUsagePercentage() {
        if (totalSpace == 0) return 0;
        return ((totalSpace - freeSpace) * 100) / totalSpace;
    }

    bool isRecording() {
        return recordingStatus == RECORDING_ACTIVE;
    }

    // Check if file exists
    bool fileExists(const char *filename) {
        if (status != SD_READY) return false;
        return SD.exists(filename);
    }

    // Delete file
    bool deleteFile(const char *filename) {
        if (status != SD_READY) return false;
        if (!SD.remove(filename)) {
            Serial.printf("ERROR: Failed to delete file: %s\r\n", filename);
            return false;
        }
        Serial.printf("✓ File deleted: %s\r\n", filename);
        updateSpaceInfo();
        return true;
    }

private:
    void createDirectories() {
        const char* dirs[] = {SNAPSHOTS_DIR, TIMELAPSE_DIR, RECORDINGS_DIR, LOGS_DIR};
        for (const char* dir : dirs) {
            if (!SD.exists(dir)) {
                if (SD.mkdir(dir)) {
                    Serial.printf("✓ Created directory: %s\r\n", dir);
                } else {
                    Serial.printf("WARNING: Failed to create directory: %s\r\n", dir);
                }
            }
        }
    }

    bool writeFile(const char *filename, const uint8_t *data, size_t length) {
        File file = SD.open(filename, FILE_WRITE);
        if (!file) {
            return false;
        }

        size_t written = file.write(data, length);
        file.close();

        return (written == length);
    }

    int countFilesInDirectory(const char *dirPath) {
        File dir = SD.open(dirPath);
        if (!dir) return 0;

        int count = 0;
        while (true) {
            File entry = dir.openNextFile();
            if (!entry) break;
            count++;
            entry.close();
        }
        dir.close();
        return count;
    }

    String getTimestamp() {
        time_t now = time(nullptr);
        struct tm timeinfo = *localtime(&now);
        char buffer[20];
        sprintf(buffer, "%04d%02d%02d_%02d%02d%02d",
                timeinfo.tm_year + 1900, timeinfo.tm_mon + 1, timeinfo.tm_mday,
                timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec);
        return String(buffer);
    }

    String getTimestampFormatted() {
        time_t now = time(nullptr);
        struct tm timeinfo = *localtime(&now);
        char buffer[30];
        sprintf(buffer, "%04d-%02d-%02d %02d:%02d:%02d",
                timeinfo.tm_year + 1900, timeinfo.tm_mon + 1, timeinfo.tm_mday,
                timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec);
        return String(buffer);
    }
};

#endif // MICROSD_MANAGER_H

/*
 * USAGE EXAMPLE:
 *
 * In your setup():
 *   MicroSDManager sd;
 *   sd.initialize(5);  // CS pin 5 (ESP32-CAM default)
 *
 * To save snapshots:
 *   camera_fb_t *fb = esp_camera_fb_get();
 *   sd.saveSnapshot(fb->buf, fb->len);
 *   esp_camera_fb_return(fb);
 *
 * To record video:
 *   sd.startRecording("my_video");
 *   // ... stream frames ...
 *   sd.recordFrame(fb->buf, fb->len);
 *   sd.stopRecording();
 *
 * Time-lapse:
 *   sd.saveTimeLapseFrame(fb->buf, fb->len, frameNumber);
 *
 * Logging:
 *   sd.writeLog("Camera initialized successfully");
 *
 * Check status:
 *   Serial.printf("SD Status: %s\r\n", sd.getStatusString().c_str());
 *   Serial.printf("Free space: %llu MB\r\n", sd.getFreeSpace());
 */

