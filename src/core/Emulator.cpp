#include"Emulator.hpp"

Emulator::Emulator()
	: cpu_bus(ram), cpu(cpu_bus)
{
	//
}
 
void Emulator::load_ROM(const std::string& rom_path)
{

	if(!cartridge.load_ROM(rom_path))
	{
		//error
	}
}


void Emulator::step()
{
	//
}