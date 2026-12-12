#pragma once

#include<cstdint>

class RAM
{
private:
	//2KB ram
	uint8_t memory[2*1024];

public:
	uint8_t read(uint8_t address);
	void write(uint8_t address, uint8_t value);
};