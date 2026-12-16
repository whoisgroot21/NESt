#pragma once

#include<cstdint>

#include"RAM.hpp"

class CPUBus
{
private:
	RAM& ram;
public:
	CPUBus(RAM& ram);

	uint8_t read(uint16_t address);
	void write(uint16_t address, uint8_t value);
};