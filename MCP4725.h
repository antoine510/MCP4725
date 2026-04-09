#pragma once

/**
 * @brief Module for handling the MCP4725 I²C communication
 */
class MCP4725 {
public:

	/**
	 * Variant number can range from MCP4725A0 to MCP4725A3 giving addresses 110000(A0) to 110011(A0)
	 * a0 is the state of the A0 pin on the chip
	 */
	MCP4725(unsigned char variant, bool a0) : _i2cAddr(0x60 | (variant << 1) | a0) {}

	enum PowerDownBits {
		PD_AWAKE, PD_SLEEP_1K, PD_SLEEP_100K, PD_SLEEP_500K
	};

	/**
	 * @brief Sets the DAC value. Lost on reset.
	 *
	 * @param value The value to write to the DAC
	 * @param pd Power down state
	 */
	void Write(unsigned int value, PowerDownBits pd = PD_AWAKE);

	/**
	 * @brief Sets the nonvolatile DAC value. Kept on reset.
	 * 
	 * @param value The value to write to the DAC
	 * @param pd Power down state
	 */
	void WriteEEPROM(unsigned int value, PowerDownBits pd = PD_AWAKE);

	/// @brief Read the current state of the chip
	/// @param ready 
	/// @param por 
	/// @param registerValue 
	/// @param registerPD 
	/// @param eepromValue 
	/// @param eepromPD 
	void Read(bool* ready, bool* por, unsigned int* registerValue, PowerDownBits* registerPD, unsigned int* eepromValue, PowerDownBits* eepromPD);

private:
	unsigned char _i2cAddr;
};
