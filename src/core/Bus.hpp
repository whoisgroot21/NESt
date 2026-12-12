#pragma once

#include<cstdint>

#include"RAM.hpp"

class Bus
{
private:
	//RAM& ram;
public:
	Bus();

	uint8_t read(uint16_t address);
	void write(uint16_t address, uint8_t value);
};