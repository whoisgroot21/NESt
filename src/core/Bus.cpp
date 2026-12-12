#include "Bus.hpp"

Bus::Bus()
{
	//
}

uint8_t Bus::read(uint16_t address)
{
	if(address<=0x1FFF)
	{
		return 0;//ram[address % 0x800];
	}
	else
	{
		//for now
		return 0;
	}
}

void Bus::write(uint16_t address, uint8_t value)
{
	if(address<=0x1FFF)
	{
		//idk filler
		if(value==0);
		else return;

		//ram[address % 0x800] = value;
	}
}