#pragma once

#include<cstdint>

#include"RAM.hpp"
#include"Cartridge.hpp"

class CPUBus
{
private:
	RAM& ram;
	Cartridge *cartridge = nullptr;

public:
	CPUBus(RAM& ram);

	void attach_cartridge(Cartridge* cartridge);

	uint8_t read(uint16_t address);
	void write(uint16_t address, uint8_t value);
};