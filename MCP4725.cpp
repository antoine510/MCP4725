#include "MCP4725.h"
#include <Wire.h>

void MCP4725::Write(unsigned int value, PowerDownBits pd) {
	Wire.beginTransmission(_i2cAddr);
	Wire.write((pd << 4) | ((value >> 8) & 0xf));
	Wire.write(value);
	Wire.endTransmission();
}

void MCP4725::WriteEEPROM(unsigned int value, PowerDownBits pd) {
	Wire.beginTransmission(_i2cAddr);
	Wire.write(0x60 | (pd << 1));
	Wire.write(value >> 4);
	Wire.write(value << 4);
	Wire.endTransmission();
}

void MCP4725::Read(bool* ready, bool* por, unsigned int* registerValue, PowerDownBits* registerPD, unsigned int* eepromValue, PowerDownBits* eepromPD) {
	if(Wire.requestFrom(_i2cAddr, 5u) != 5u) return;
	uint8_t b = Wire.read();
	*ready = b >> 7;
	*por = (b >> 6) & 0x1;
	*registerPD = (PowerDownBits)((b >> 1) & 0x3);
	*registerValue = (Wire.read() << 4) | (Wire.read() >> 4);
	b = Wire.read();
	*eepromPD = (PowerDownBits)((b >> 5) & 0x3);
	*eepromValue = (b & 0xf) << 8 | Wire.read();
}
