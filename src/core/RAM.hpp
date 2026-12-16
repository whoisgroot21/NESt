#pragma once

#include<cstdint>

//Serparate class just for the sake of //nasjhcsajbcjhasb
class RAM
{
private:
	//2KB ram
	uint8_t memory[2*1024];

public:
	uint8_t read(uint16_t address);
	void write(uint16_t address, uint8_t value);
};