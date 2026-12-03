/*!
 * @file SM_16UOUT.h
 *
 * Designed specifically to work with the Sequent Microsystems
 * Sixteen 0-10V Analog Outputs 8-Layer Stackable HAT for Raspberry Pi
 *
 * ----> https://sequentmicrosystems.com/products/sixteen-0-10v-analog-outputs
 *
 *   This card uses I2C to communicate.
 *   Register map and behaviour ported from the 16uout-rpi driver:
 *   https://github.com/SequentMicrosystems/16uout-rpi
 *
 *   Written for Sequent Microsystems
 *
 *   Software License Agreement (MIT License)
 *
 *  Copyright (c) 2026, Sequent Microsystems
 *
 */
#ifndef __SM_16UOUT__
#define __SM_16UOUT__

#include <Arduino.h>
#include <Wire.h>

#define SM_16UOUT_U_OUT_CH_NO 16
#define SM_16UOUT_LED_CH_NO 16
#define SM_16UOUT_ANALOG_VAL_SIZE 2

#define SM_16UOUT_SLAVE_OWN_ADDRESS_BASE 0x72

#define SM_16UOUT_CALIBRATION_KEY 0xaa
#define SM_16UOUT_RESET_CALIBRATION_KEY 0x55
#define SM_16UOUT_WDT_RESET_SIGNATURE 0xca
#define SM_16UOUT_WDT_RESET_COUNT_SIGNATURE 0xbe
#define SM_16UOUT_WDT_MAX_OFF_INTERVAL_S (1UL << 20)

#define SM_16UOUT_VOLT_TO_MILIVOLT 1000

// Calibration status, see readCalibStatus()
#define SM_16UOUT_CALIB_IN_PROGRESS 0
#define SM_16UOUT_CALIB_DONE 1
#define SM_16UOUT_CALIB_ERROR 2

// Calibration channel codes
#define SM_16UOUT_CALIB_NOTHING 0
#define SM_16UOUT_CALIB_U_OUT_CH1 1
#define SM_16UOUT_CALIB_LAST_CH 16

enum
{
	/* i2c memory addresses */
	SM_16UOUT_I2C_MEM_LEDS,
	SM_16UOUT_I2C_MEM_LED_SET = SM_16UOUT_I2C_MEM_LEDS + 2,
	SM_16UOUT_I2C_MEM_LED_CLR,

	SM_16UOUT_I2C_MEM_U_OUT,
	SM_16UOUT_I2C_U0_10_OUT_VAL_END = SM_16UOUT_I2C_MEM_U_OUT
		+ SM_16UOUT_U_OUT_CH_NO * SM_16UOUT_ANALOG_VAL_SIZE,

	SM_16UOUT_I2C_MEM_CALIB_VALUE,
	SM_16UOUT_I2C_MEM_CALIB_CHANNEL = SM_16UOUT_I2C_MEM_CALIB_VALUE + 4,
	SM_16UOUT_I2C_MEM_CALIB_KEY,
	SM_16UOUT_I2C_MEM_CALIB_STATUS,
	SM_16UOUT_I2C_MODBUS_SETINGS_ADD, //5 bytes
	SM_16UOUT_I2C_NBS1,
	SM_16UOUT_I2C_MBS2,
	SM_16UOUT_I2C_MBS3,
	SM_16UOUT_I2C_MODBUS_ID_OFFSET_ADD,
	SM_16UOUT_I2C_MEM_WDT_RESET_ADD,
	SM_16UOUT_I2C_MEM_WDT_INTERVAL_SET_ADD,
	SM_16UOUT_I2C_MEM_WDT_INTERVAL_GET_ADD = SM_16UOUT_I2C_MEM_WDT_INTERVAL_SET_ADD + 2,
	SM_16UOUT_I2C_MEM_WDT_INIT_INTERVAL_SET_ADD = SM_16UOUT_I2C_MEM_WDT_INTERVAL_GET_ADD + 2,
	SM_16UOUT_I2C_MEM_WDT_INIT_INTERVAL_GET_ADD = SM_16UOUT_I2C_MEM_WDT_INIT_INTERVAL_SET_ADD + 2,
	SM_16UOUT_I2C_MEM_WDT_RESET_COUNT_ADD = SM_16UOUT_I2C_MEM_WDT_INIT_INTERVAL_GET_ADD + 2,
	SM_16UOUT_I2C_MEM_WDT_CLEAR_RESET_COUNT_ADD = SM_16UOUT_I2C_MEM_WDT_RESET_COUNT_ADD + 2,
	SM_16UOUT_I2C_MEM_WDT_POWER_OFF_INTERVAL_SET_ADD,
	SM_16UOUT_I2C_MEM_WDT_POWER_OFF_INTERVAL_GET_ADD = SM_16UOUT_I2C_MEM_WDT_POWER_OFF_INTERVAL_SET_ADD + 4,
	SM_16UOUT_I2C_MEM_DIAG_TEMPERATURE_ADD = SM_16UOUT_I2C_MEM_WDT_POWER_OFF_INTERVAL_GET_ADD + 4,
	SM_16UOUT_I2C_DIAG_24V_MEM_ADD,
	SM_16UOUT_I2C_DIAG_24V_MEM_ADD1,
	SM_16UOUT_I2C_DIAG_5V_MEM_ADD,
	SM_16UOUT_I2C_DIAG_5V_MEM_ADD1,
	SM_16UOUT_I2C_CAN_REC_MPS_MEM_ADD,

	SM_16UOUT_I2C_DIAG_12V_MEM_ADD,
	SM_16UOUT_I2C_DIAG_12V_MEM_ADD1,
	SM_16UOUT_I2C_MEM_BUTTON,

	SM_16UOUT_I2C_MEM_REVISION_HW_MAJOR_ADD = 250,
	SM_16UOUT_I2C_MEM_REVISION_HW_MINOR_ADD,
	SM_16UOUT_I2C_MEM_REVISION_MAJOR_ADD,
	SM_16UOUT_I2C_MEM_REVISION_MINOR_ADD,

	SM_16UOUT_SLAVE_BUFF_SIZE = 255,
};

/*!
 * @brief SM_16UOUT class
 */
class SM_16UOUT
{
public:
	/*!
	 * @brief Class constructor.
	 * @param stack - stack level set from the DIP switches on the card [0..7]
	 * @param wire - I2C bus to use (default Wire)
	 */
	SM_16UOUT(uint8_t stack = 0, TwoWire *wire = &Wire);

	/*!
	 * @brief Check card presence (reads the firmware version register).
	 * @param initWire - call wire->begin() first; pass false if you already
	 *        started the bus yourself (e.g. Wire.begin(sda, scl) on ESP32)
	 * @return Returns true if the card is detected
	 */
	bool begin(bool initWire = true);

	/*!
	 * @brief Return card existence status
	 * @return Returns true if the card is present
	 */
	bool isAlive();

	/*!
	 * @brief Set one 0-10V output
	 * @param channel - output channel 1..16 as printed on the card
	 * @param volts - output voltage [0..10] V, 1 mV resolution
	 * @return Returns true if successful
	 */
	bool writeVoltage(uint8_t channel, float volts);

	/*!
	 * @brief Read back the value set on one 0-10V output
	 * @param channel - output channel 1..16
	 * @return voltage in volts, negative on error
	 */
	float readVoltage(uint8_t channel);

	/*!
	 * @brief Turn one general purpose LED on or off
	 * @param led - LED number 1..16
	 * @param val - true: on
	 * @return Returns true if successful
	 */
	bool writeLed(uint8_t led, bool val);

	/*!
	 * @brief Write all LEDs as a 16 bits bitmap (bit0 = LED 1)
	 * @param val - the bitmap of the LEDs states
	 * @return Returns true if successful
	 */
	bool writeLed(uint16_t val);

	/*!
	 * @brief Read one LED state
	 * @param led - LED number 1..16
	 * @return true if the LED is on, false if off or on error
	 */
	bool readLed(uint8_t led);

	/*!
	 * @brief Read all LEDs as a 16 bits bitmap (bit0 = LED 1)
	 * @return the bitmap [0..65535] or -1 on error
	 */
	long readLed();

	/*!
	 * @brief Read the current state of the push button on the card
	 * @return true if the button is pushed, false if released or on error
	 */
	bool readButton();

	/*!
	 * @brief Read and clear the button latch
	 * @return true if the button has been pushed since the last call,
	 *         false otherwise or on error
	 */
	bool readButtonLatch();

	/*!
	 * @brief Calibrate one 0-10V output. Calibration is done in two points at
	 *        least 5 V apart: set the output, measure it, then send the measured
	 *        value with this function. A wrong value miscalibrates the card;
	 *        use calibVoltageReset() to return to the factory calibration.
	 * @param channel - output channel 1..16
	 * @param value - the voltage measured on the output, in volts
	 * @return Returns true if successful
	 */
	bool calibVoltage(uint8_t channel, float value);

	/*!
	 * @brief Reset the calibration of one 0-10V output
	 * @param channel - output channel 1..16
	 * @return Returns true if successful
	 */
	bool calibVoltageReset(uint8_t channel);

	/*!
	 * @brief Read the status of the last calibration operation
	 * @return SM_16UOUT_CALIB_IN_PROGRESS, SM_16UOUT_CALIB_DONE,
	 *         SM_16UOUT_CALIB_ERROR, or -1 on read error
	 */
	int readCalibStatus();

	/*!
	 * @brief Read the card firmware version
	 * @param major - pointer to store the major version
	 * @param minor - pointer to store the minor version
	 * @return Returns true if successful
	 */
	bool readFirmwareVersion(uint8_t *major, uint8_t *minor);

	/*!
	 * @brief Reload the card watchdog timer (must be called before the period
	 *        expires); enables the watchdog if it is disabled
	 * @return Returns true if successful
	 */
	bool wdtReload();

	/*!
	 * @brief Set the watchdog period
	 * @param period - seconds [1..65535]
	 * @return Returns true if successful
	 */
	bool wdtSetPeriod(uint16_t period);

	/*!
	 * @brief Read the watchdog period
	 * @return period in seconds or -1 on error
	 */
	long wdtGetPeriod();

	/*!
	 * @brief Set the watchdog initial period, loaded after power-up to give the host time to boot
	 * @param period - seconds [1..65535]
	 * @return Returns true if successful
	 */
	bool wdtSetInitPeriod(uint16_t period);

	/*!
	 * @brief Read the watchdog initial period
	 * @return period in seconds or -1 on error
	 */
	long wdtGetInitPeriod();

	/*!
	 * @brief Set how long the power stays off when the watchdog expires
	 * @param period - seconds [1..1048576]
	 * @return Returns true if successful
	 */
	bool wdtSetOffPeriod(uint32_t period);

	/*!
	 * @brief Read the watchdog power off period
	 * @return period in seconds or -1 on error
	 */
	long wdtGetOffPeriod();

	/*!
	 * @brief Read how many times the watchdog has reset the host
	 * @return reset count or -1 on error
	 */
	long wdtGetResetCount();

	/*!
	 * @brief Clear the watchdog reset counter
	 * @return Returns true if successful
	 */
	bool wdtClearResetCount();

	/*!
	 * @brief Write the RS485 port settings (the card works as a Modbus RTU slave).
	 *        With mode 0 the port is released and the defaults are written
	 *        (38400 baud, 1 stop bit, no parity, address 1); the other
	 *        arguments are then ignored, as in the 16uout-rpi driver.
	 * @param mode - 0: disabled, 1: Modbus RTU
	 * @param baud - [1200..115200]
	 * @param stopBits - 1 or 2
	 * @param parity - 0: none, 1: odd, 2: even (as written in the 16uout-rpi help)
	 * @param address - Modbus slave address [1..254]
	 * @return Returns true if successful
	 */
	bool writeRS485Config(uint8_t mode, uint32_t baud, uint8_t stopBits,
		uint8_t parity, uint8_t address);

	/*!
	 * @brief Read the RS485 port settings
	 * @return Returns true if successful
	 */
	bool readRS485Config(uint8_t *mode, uint32_t *baud, uint8_t *stopBits,
		uint8_t *parity, uint8_t *address);

private:
	uint8_t _stack;
	uint8_t _hwAdd;
	bool _detected;
	TwoWire *_wire;
	bool calibSet(uint8_t channel, float value);
	bool calibReset(uint8_t channel);
	int writeBuff(uint8_t add, uint8_t *buff, uint8_t size);
	int readBuff(uint8_t add, uint8_t *buff, uint8_t size);
	int writeByte(uint8_t add, uint8_t value);
	int writeWord(uint8_t add, uint16_t value);
	int writeDWord(uint8_t add, uint32_t value);
	int readByte(uint8_t add, uint8_t *value);
	int readWord(uint8_t add, uint16_t *value);
	int readDWord(uint8_t add, uint32_t *value);
};

#endif //__SM_16UOUT__
