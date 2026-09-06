#include "Bus.hpp"

Bus::Bus()
{
	//
}

uint8_t Bus::read(uint8_t address)
{
	if(address<=0x1FFF)
	{
		return 0;//memory[address % 0x800];
	}
	else
	{
		//for now
		return 0;
	}
}

void Bus::write(uint8_t address, uint8_t value)
{
	if(address<=0x1FFF)
	{
		//memory[address % 0x800] = value;
	}
}