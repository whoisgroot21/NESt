#include "CPUBus.hpp"

CPUBus::CPUBus(RAM& ram)
	:ram(ram)
{}

void CPUBus::attach_cartridge(Cartridge* cartridge)
{
	this->cartridge = cartridge;
}

uint8_t CPUBus::read(uint16_t address)
{
	if(address<=0x1FFF)
	{
		return ram.read(address % 0x800);
	}
	else if(address>=0x8000)
	{
		//mapper/ROM read
		return 0;//something returned
	}
	else
	{
		//for now
		return 0;
	}
}

void CPUBus::write(uint16_t address, uint8_t value)
{
	if(address<=0x1FFF)
	{
		ram.write(address % 0x800, value);
	}
}