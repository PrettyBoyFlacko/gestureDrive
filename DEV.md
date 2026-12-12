# Developer Documentation
This for any additional information not found in the README. Intended for developers who are interested in building the firmware and running other scripts such as the ones in the test folder.

**For code documentation see the source code itself**

### Configuration
Inside firmware/include/config.h is where you can set options such as:
* Wifi Name
* UDP Port number
* Pinout
* If the sterring is an ackermann
* If you are using a differential

### Building
The easiest way to build and flash the firmware is to use VSCode with the PlatformIO extension. Once you installed those, click on the extension and choose which Build to build and Upload to flash.

Currently if you are in test-framework-merge, there will be two frameworks. You can select either one.

### Debugging with JTAG
There are a variety of JTAG debuggers out there. If you have a Raspberry Pi Pico, we recommend 
[JTAGprobe](https://github.com/lonehog/JTAGprobe).

With the Raspberry Pi Pico's USB facing forward:
 GPIO        | ESP Pinout   |GPIO Pico Pinout  |
| --------   | ---------    |----------                     |
| SWCLK_TCK  | 13           | 19 (right, 5th bottom)        |
| SWDIO_TMS  | 14           | 14 (left, 2nd bottom)         |
| TDI        | 12           | 18 (right, 4th bottom)        |
| TDO        | 15           | 21 (right, 7th bottom)        |
