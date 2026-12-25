#include "CPUBus.hpp"

#include "Mapper.hpp"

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
		if(!cartridge) return 0;
		return cartridge->mapper->CPU_read(address);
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