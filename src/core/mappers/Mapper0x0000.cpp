#include "Mapper0x0000.hpp"


uint8_t Mapper0x0000::CPU_read(uint16_t address)
{	
	if(address>=0x6000 && address<=0x7FFF)
	{
		return data.prg_ram[(address-0x6000)%(8*1024)];
	}
	else if(address>=0x8000)
	{
		return data.prg_rom[(address-0x8000)%data.prg_rom.size()];
	}
	else
	{
		//invalid address space
		return 0;
	}
	
}

void Mapper0x0000::CPU_write([[maybe_unused]]uint16_t address, [[maybe_unused]]uint8_t value){}

uint8_t Mapper0x0000::PPU_read(uint16_t address)
{
	return data.chr_rom[address%0x2000];
}

void Mapper0x0000::PPU_write([[maybe_unused]]uint16_t address, [[maybe_unused]]uint8_t value){}