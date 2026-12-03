# Sequent-16uout-Library
Arduino library for Sequent Microsystems [Sixteen 0-10V Analog Outputs 8-Layer Stackable HAT for Raspberry Pi](https://sequentmicrosystems.com/products/sixteen-0-10v-analog-outputs)

The register map and behaviour are ported from the card's Raspberry Pi driver, [16uout-rpi](https://github.com/SequentMicrosystems/16uout-rpi).

## Install
### Library manager
Go to **Tools**>>**Manage Libraries..** menu and search for *SM_16UOUT* and click install
### Manual install
To download click <>Code > [Download ZIP](https://github.com/SequentMicrosystems/Sequent-16uout-Library/archive/refs/heads/main.zip) button from the main [page](https://github.com/SequentMicrosystems/Sequent-16uout-Library), rename the uncompressed folder to "SM_16UOUT"
and copy to the libraries subdirectory of your sketchbook directory ("This PC > Documents > Arduino > libraries" for a Windows PC
 or "Home > arduino > libraries" on Linux PC). Now launch the Arduino environment. If you open the Sketch > Include Library menu, you should see SM_16UOUT inside.
 The library will be compiled with sketches that use it. Open an arduino sketch, go to File > Examples > SM_16UOUT > and choose your example to run.

## Usage
There are three ways to control the Sixteen 0-10V Analog Outputs HAT from the Arduino environment.

### Method 1: Using any Arduino controller
You can use this method with any Arduino card with an I2C port by connecting I2C-SDA, I2C-SCL, +5V and GND, as shown in the following table.

| SIGNAL | PIN# |CONN| PIN# | SIGNAL|
|---|---|---|---|---|
| | --1 | O - O | 2-- |  +5V |
| I2C-SDA | --3| O - O | 4-- |  +5V |
| I2C-SCL |-- 5|O - O| 6--|  GND |
|  |-- 7|O - O| 8--||
| GND |-- 9|O - O|10--||
| |--11|O - O|12--||
| |--13|O - O|14--| GND|
| |--15|O - O|16--||
||--17|O - O|18--||
||--19|O - O|20--|  GND|
||--21|O - O|22--||
||--23|O - O|24--||
|GND |--25|O - O|26--||
||--27|O - O|28--||
||--29|O - O|30--|  GND|
||--31|O - O|32--||
||--33|O - O|34--|  GND|
||--35|O - O|36--||
||--37|O - O|38--||
|GND |--39|O - O|40--||

### Method 2: Using the SM Arduino Raspberry Pi Replacement Kit
Sequent Microsystems [Arduino Uno, Nano, Teensy, Feather or ESP32 Raspberry Pi Replacement Kit](https://sequentmicrosystems.com/products/raspberry-pi-replacement-card) is an inexpensive adapter which can be used to control any of our HATs using Uno, Nano, Teensy, Feather or ESP32. Plug the Sixteen 0-10V Analog Outputs HAT into the 40 pin connector of the adapter and write your Arduino software.

### Method 3: Using the SM ESP32-Pi Raspberry Pi Alternative Card
ESP32-Pi is a Raspberry Pi alternate solution that can directly control the Sixteen 0-10V Analog Outputs HAT.
In your sketchbook set the board type to DOIT ESP32 DEVKIT V1: Tool >> Board >> ESP32 Arduino >> DOIT ESP32 DEVKIT V1

If you start the I2C bus yourself (for example `Wire.begin(sda, scl)` on an ESP32), call `card.begin(false)` so the library does not restart it.

## Examples
- **outputs**: set the sixteen 0-10V outputs and read back the values.
- **button**: use the push button latch and the general purpose LEDs.
- **watchdog**: set and reload the card watchdog, read the RS485 port settings.

## Functions prototypes
Channel and LED numbers are 1..16 as printed on the card. Bitmaps use bit 0 for LED 1.

```C++
SM_16UOUT(uint8_t stack = 0, TwoWire *wire = &Wire); // stack level from the DIP switches [0..7]
bool begin(bool initWire = true);  // detect the card, returns true if found
bool isAlive();                    // card detected by begin()

// 0-10V outputs
bool writeVoltage(uint8_t channel, float volts); // [0..10] V, 1 mV resolution
float readVoltage(uint8_t channel);              // volts, negative on error

// General purpose LEDs
bool writeLed(uint8_t led, bool val);
bool writeLed(uint16_t val);       // all LEDs as a bitmap
bool readLed(uint8_t led);
long readLed();                    // bitmap, -1 on error

// Push button
bool readButton();                 // true while pushed
bool readButtonLatch();            // true if pushed since the last call (clears the latch)

// Calibration (two points at least 5 V apart; a wrong value miscalibrates the card)
bool calibVoltage(uint8_t channel, float value); // value measured on the output, volts
bool calibVoltageReset(uint8_t channel);         // back to the factory calibration
int readCalibStatus();             // SM_16UOUT_CALIB_IN_PROGRESS / _DONE / _ERROR, -1 on error

// Board info
bool readFirmwareVersion(uint8_t *major, uint8_t *minor);

// Watchdog (all periods in seconds)
bool wdtReload();
bool wdtSetPeriod(uint16_t period);
long wdtGetPeriod();
bool wdtSetInitPeriod(uint16_t period);
long wdtGetInitPeriod();
bool wdtSetOffPeriod(uint32_t period);
long wdtGetOffPeriod();
long wdtGetResetCount();
bool wdtClearResetCount();

// RS485 port (Modbus RTU slave): mode 0 = disabled (writes the defaults), 1 = Modbus RTU;
// baud 1200..115200; address 1..254; parity 0 = none, 1 = odd, 2 = even (per the 16uout-rpi help)
bool writeRS485Config(uint8_t mode, uint32_t baud, uint8_t stopBits, uint8_t parity, uint8_t address);
bool readRS485Config(uint8_t *mode, uint32_t *baud, uint8_t *stopBits, uint8_t *parity, uint8_t *address);
```
