# Gesture Drive
GestureDrive is a real-time gesture-controlled
robotic car that uses computer vision to translate hand
movements into motion commands. The system interprets
hand gestures captured by a camera and converts them
into actions such as moving forward, moving backward,
and turning.

## Requirements
These are to build an example car. You can a similar process to build any car.
* **Python 3.9+**
* **esptool** (easiest) or **PlatformIO**
* **3D Printer**
* **All materials from BOM.csv**

For a tutorial on how to GestureDrive, go to [TUTORIAL.md](TUTORIAL)
For developer specific documentation, go to [DEV.md](DEV)

## User Setup
On the right side under Releases, click on the latest (or any) version and download the zip file. There will be different folders.
* [pc](#pc) - Gesture Control Software
* [bin](#bin) - Binary to flash into ESP32. Use esptool
* [printing](#printing) - STL files for 3D printing the car.
* [hardware](#hardware) - BOM.csv and high-level schematic.

### PC
There are different arguments for gesture_control.py.
* **--camera** Selects device camera. Default is first camera.
* **--udp**  Send commands over WiFi UDP Default ESP32 host 192.168.4.1
* **--port** Specify port number. Default is 8888.
* **--serial** Send commands over USB serial instead of UDP.

If your Python version is above 3.14, activate the virtual environment in .venv

### Bin
This release comes with a flash script that uses esptool. Simply run the script using Python. For PlatformIO follow their [Quick Start](https://docs.piolabs.com/get-started/quick-start) guide. 

### Printing
Upload the STL files into your printer.

### Hardware
BOM.csv has all the parts needed to build the example car. The schematic below provides a rough view of how parts are connected.
<img src="hardware/gesture-drive-schem.png" alt="High level schematic" width="700" />
