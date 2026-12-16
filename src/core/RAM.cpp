#include "RAM.hpp"

uint8_t RAM::read(uint16_t address)
{
	return memory[address];
}

void RAM::write(uint16_t address, uint8_t value)
{
	memory[address] = value;
}