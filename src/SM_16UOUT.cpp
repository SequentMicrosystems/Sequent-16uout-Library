#include "SM_16UOUT.h"
#include <math.h>
#include <string.h>

#define SM_16UOUT_OK 0

SM_16UOUT::SM_16UOUT(uint8_t stack, TwoWire *wire)
{
	if (stack > 7)
		stack = 7;
	_stack = stack;
	_hwAdd = SM_16UOUT_SLAVE_OWN_ADDRESS_BASE + stack;
	_detected = false;
	_wire = wire;
}

bool SM_16UOUT::begin(bool initWire)
{
	uint8_t value = 0;

	if (initWire)
		_wire->begin();
	_detected = false;
	_hwAdd = SM_16UOUT_SLAVE_OWN_ADDRESS_BASE + _stack;
	// card presence check from 16uout-rpi boardCheck()
	if (SM_16UOUT_OK != readByte(SM_16UOUT_I2C_MEM_REVISION_MAJOR_ADD, &value))
		return false;
	_detected = true;
	return true;
}

bool SM_16UOUT::isAlive()
{
	return _detected;
}

bool SM_16UOUT::writeVoltage(uint8_t channel, float volts)
{
	int16_t raw = 0;

	if (channel < 1 || channel > SM_16UOUT_U_OUT_CH_NO)
		return false;
	if (!(0 <= volts && volts <= 10))
		return false;
	// value stored in millivolts, rounded up as in 16uout-rpi val16Set()
	raw = (int16_t)ceil(volts * (float)SM_16UOUT_VOLT_TO_MILIVOLT);
	return SM_16UOUT_OK
		== writeWord(SM_16UOUT_I2C_MEM_U_OUT + SM_16UOUT_ANALOG_VAL_SIZE * (channel - 1),
			(uint16_t)raw);
}

float SM_16UOUT::readVoltage(uint8_t channel)
{
	uint16_t raw = 0;

	if (channel < 1 || channel > SM_16UOUT_U_OUT_CH_NO)
		return -1;
	if (SM_16UOUT_OK
		!= readWord(SM_16UOUT_I2C_MEM_U_OUT + SM_16UOUT_ANALOG_VAL_SIZE * (channel - 1),
			&raw))
		return -1;
	return (float)raw / SM_16UOUT_VOLT_TO_MILIVOLT;
}

bool SM_16UOUT::writeLed(uint8_t led, bool val)
{
	if (led < 1 || led > SM_16UOUT_LED_CH_NO)
		return false;
	if (val)
		return SM_16UOUT_OK == writeByte(SM_16UOUT_I2C_MEM_LED_SET, led);
	return SM_16UOUT_OK == writeByte(SM_16UOUT_I2C_MEM_LED_CLR, led);
}

bool SM_16UOUT::writeLed(uint16_t val)
{
	return SM_16UOUT_OK == writeWord(SM_16UOUT_I2C_MEM_LEDS, val);
}

bool SM_16UOUT::readLed(uint8_t led)
{
	uint16_t val = 0;

	if (led < 1 || led > SM_16UOUT_LED_CH_NO)
		return false;
	if (SM_16UOUT_OK != readWord(SM_16UOUT_I2C_MEM_LEDS, &val))
		return false;
	return (val & (1U << (led - 1))) != 0;
}

long SM_16UOUT::readLed()
{
	uint16_t val = 0;

	if (SM_16UOUT_OK != readWord(SM_16UOUT_I2C_MEM_LEDS, &val))
		return -1;
	return (long)val;
}

bool SM_16UOUT::readButton()
{
	uint8_t val = 0;

	if (SM_16UOUT_OK != readByte(SM_16UOUT_I2C_MEM_BUTTON, &val))
		return false;
	return (val & 1) != 0;
}

bool SM_16UOUT::readButtonLatch()
{
	uint8_t val = 0;

	if (SM_16UOUT_OK != readByte(SM_16UOUT_I2C_MEM_BUTTON, &val))
		return false;
	if ((val & 2) == 0)
		return false;
	// clear the latch, as in 16uout-rpi buttonLatchGet()
	writeByte(SM_16UOUT_I2C_MEM_BUTTON, 0);
	return true;
}

bool SM_16UOUT::calibSet(uint8_t channel, float value)
{
	uint8_t buff[6];
	uint32_t raw = 0;

	memcpy(&raw, &value, 4);
	for (uint8_t i = 0; i < 4; i++)
		buff[i] = (uint8_t)((raw >> (8 * i)) & 0xff);
	buff[4] = channel;
	buff[5] = SM_16UOUT_CALIBRATION_KEY;
	return SM_16UOUT_OK == writeBuff(SM_16UOUT_I2C_MEM_CALIB_VALUE, buff, 6);
}

bool SM_16UOUT::calibReset(uint8_t channel)
{
	uint8_t buff[2];

	buff[0] = channel;
	buff[1] = SM_16UOUT_RESET_CALIBRATION_KEY;
	return SM_16UOUT_OK == writeBuff(SM_16UOUT_I2C_MEM_CALIB_CHANNEL, buff, 2);
}

bool SM_16UOUT::calibVoltage(uint8_t channel, float value)
{
	if (channel < 1 || channel > SM_16UOUT_U_OUT_CH_NO)
		return false;
	return calibSet(SM_16UOUT_CALIB_U_OUT_CH1 + (channel - 1), value);
}

bool SM_16UOUT::calibVoltageReset(uint8_t channel)
{
	if (channel < 1 || channel > SM_16UOUT_U_OUT_CH_NO)
		return false;
	return calibReset(SM_16UOUT_CALIB_U_OUT_CH1 + (channel - 1));
}

int SM_16UOUT::readCalibStatus()
{
	uint8_t val = 0;

	if (SM_16UOUT_OK != readByte(SM_16UOUT_I2C_MEM_CALIB_STATUS, &val))
		return -1;
	return val;
}

bool SM_16UOUT::readFirmwareVersion(uint8_t *major, uint8_t *minor)
{
	uint8_t buff[2];

	if (major == NULL || minor == NULL)
		return false;
	if (SM_16UOUT_OK != readBuff(SM_16UOUT_I2C_MEM_REVISION_MAJOR_ADD, buff, 2))
		return false;
	*major = buff[0];
	*minor = buff[1];
	return true;
}

bool SM_16UOUT::wdtReload()
{
	return SM_16UOUT_OK
		== writeByte(SM_16UOUT_I2C_MEM_WDT_RESET_ADD, SM_16UOUT_WDT_RESET_SIGNATURE);
}

bool SM_16UOUT::wdtSetPeriod(uint16_t period)
{
	if (period == 0)
		return false;
	return SM_16UOUT_OK == writeWord(SM_16UOUT_I2C_MEM_WDT_INTERVAL_SET_ADD, period);
}

long SM_16UOUT::wdtGetPeriod()
{
	uint16_t val = 0;

	if (SM_16UOUT_OK != readWord(SM_16UOUT_I2C_MEM_WDT_INTERVAL_GET_ADD, &val))
		return -1;
	return val;
}

bool SM_16UOUT::wdtSetInitPeriod(uint16_t period)
{
	if (period == 0)
		return false;
	return SM_16UOUT_OK
		== writeWord(SM_16UOUT_I2C_MEM_WDT_INIT_INTERVAL_SET_ADD, period);
}

long SM_16UOUT::wdtGetInitPeriod()
{
	uint16_t val = 0;

	if (SM_16UOUT_OK != readWord(SM_16UOUT_I2C_MEM_WDT_INIT_INTERVAL_GET_ADD, &val))
		return -1;
	return val;
}

bool SM_16UOUT::wdtSetOffPeriod(uint32_t period)
{
	if (period == 0 || period > SM_16UOUT_WDT_MAX_OFF_INTERVAL_S)
		return false;
	return SM_16UOUT_OK
		== writeDWord(SM_16UOUT_I2C_MEM_WDT_POWER_OFF_INTERVAL_SET_ADD, period);
}

long SM_16UOUT::wdtGetOffPeriod()
{
	uint32_t val = 0;

	if (SM_16UOUT_OK
		!= readDWord(SM_16UOUT_I2C_MEM_WDT_POWER_OFF_INTERVAL_GET_ADD, &val))
		return -1;
	return (long)val;
}

long SM_16UOUT::wdtGetResetCount()
{
	uint16_t val = 0;

	if (SM_16UOUT_OK != readWord(SM_16UOUT_I2C_MEM_WDT_RESET_COUNT_ADD, &val))
		return -1;
	return val;
}

bool SM_16UOUT::wdtClearResetCount()
{
	return SM_16UOUT_OK
		== writeByte(SM_16UOUT_I2C_MEM_WDT_CLEAR_RESET_COUNT_ADD,
			SM_16UOUT_WDT_RESET_COUNT_SIGNATURE);
}

/*
 * The card stores the settings as a packed 5 byte bit-field structure:
 * baud:24, mode:4, parity:2, stopBits:2, address:8 (LSB first).
 * It is packed by hand so it does not depend on the compiler bit-field layout.
 */
bool SM_16UOUT::writeRS485Config(uint8_t mode, uint32_t baud, uint8_t stopBits,
	uint8_t parity, uint8_t address)
{
	uint8_t buff[5];

	if (mode == 0)
	{
		// disable Modbus and free the RS485 port, defaults from 16uout-rpi
		baud = 38400;
		stopBits = 1;
		parity = 0;
		address = 1;
	}
	else
	{
		if (mode != 1)
			return false;
		if (address < 1 || address > 254)
			return false;
		if (baud > 115200 || baud < 1200)
			return false;
		if (stopBits < 1 || stopBits > 2)
			return false;
		if (parity > 2)
			return false;
	}
	buff[0] = (uint8_t)(baud & 0xff);
	buff[1] = (uint8_t)((baud >> 8) & 0xff);
	buff[2] = (uint8_t)((baud >> 16) & 0xff);
	buff[3] = (mode & 0x0f) | ((parity & 0x03) << 4) | ((stopBits & 0x03) << 6);
	buff[4] = address;
	return SM_16UOUT_OK == writeBuff(SM_16UOUT_I2C_MODBUS_SETINGS_ADD, buff, 5);
}

bool SM_16UOUT::readRS485Config(uint8_t *mode, uint32_t *baud,
	uint8_t *stopBits, uint8_t *parity, uint8_t *address)
{
	uint8_t buff[5];

	if (mode == NULL || baud == NULL || stopBits == NULL || parity == NULL
		|| address == NULL)
		return false;
	if (SM_16UOUT_OK != readBuff(SM_16UOUT_I2C_MODBUS_SETINGS_ADD, buff, 5))
		return false;
	*baud = (uint32_t)buff[0] | ((uint32_t)buff[1] << 8)
		| ((uint32_t)buff[2] << 16);
	*mode = buff[3] & 0x0f;
	*parity = (buff[3] >> 4) & 0x03;
	*stopBits = (buff[3] >> 6) & 0x03;
	*address = buff[4];
	return true;
}

/*
 ***************** I2C access functions ****************************
 * Multi-byte values are little endian, as on the card.
 */
int SM_16UOUT::writeBuff(uint8_t add, uint8_t *buff, uint8_t size)
{
	_wire->beginTransmission(_hwAdd);
	_wire->write(add);
	for (uint8_t i = 0; i < size; i++)
		_wire->write(buff[i]);
	return _wire->endTransmission();
}

int SM_16UOUT::readBuff(uint8_t add, uint8_t *buff, uint8_t size)
{
	if (buff == NULL)
		return -1;
	_wire->beginTransmission(_hwAdd);
	_wire->write(add);
	if (_wire->endTransmission() != 0)
		return -1;
	_wire->requestFrom(_hwAdd, size);
	if (_wire->available() < size)
		return -1;
	for (uint8_t i = 0; i < size; i++)
		buff[i] = _wire->read();
	return 0;
}

int SM_16UOUT::writeByte(uint8_t add, uint8_t value)
{
	return writeBuff(add, &value, 1);
}

int SM_16UOUT::writeWord(uint8_t add, uint16_t value)
{
	uint8_t buff[2];

	buff[0] = (uint8_t)(value & 0xff);
	buff[1] = (uint8_t)(value >> 8);
	return writeBuff(add, buff, 2);
}

int SM_16UOUT::writeDWord(uint8_t add, uint32_t value)
{
	uint8_t buff[4];

	for (uint8_t i = 0; i < 4; i++)
		buff[i] = (uint8_t)((value >> (8 * i)) & 0xff);
	return writeBuff(add, buff, 4);
}

int SM_16UOUT::readByte(uint8_t add, uint8_t *value)
{
	return readBuff(add, value, 1);
}

int SM_16UOUT::readWord(uint8_t add, uint16_t *value)
{
	uint8_t buff[2];

	if (value == NULL)
		return -1;
	if (0 != readBuff(add, buff, 2))
		return -1;
	*value = (uint16_t)buff[0] | ((uint16_t)buff[1] << 8);
	return 0;
}

int SM_16UOUT::readDWord(uint8_t add, uint32_t *value)
{
	uint8_t buff[4];

	if (value == NULL)
		return -1;
	if (0 != readBuff(add, buff, 4))
		return -1;
	*value = (uint32_t)buff[0] | ((uint32_t)buff[1] << 8)
		| ((uint32_t)buff[2] << 16) | ((uint32_t)buff[3] << 24);
	return 0;
}
