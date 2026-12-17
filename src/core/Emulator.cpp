#include"Emulator.hpp"

Emulator::Emulator()
	: cpu_bus(ram), cpu(cpu_bus)
{
}
 
void Emulator::insert_cartridge(const std::string& rom_path)
{
	cartridge = Cartridge::from_ROM(rom_path);

	if(!cartridge)
	{
		//error handling
	}

	cpu_bus.attach_cartridge(cartridge.get());
}


void Emulator::step()
{
	//
}