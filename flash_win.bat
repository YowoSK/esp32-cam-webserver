@echo off
REM Flash ESP32-CAM and open serial monitor (PlatformIO required)




pauseplatformio device monitor -b 115200platformio run --target upload
necho Upload finished. Opening serial monitor (press Ctrl-C to exit)...necho Building and uploading...