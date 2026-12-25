#include"Emulator.hpp"

#include<iostream>

Emulator::Emulator()
	: cpu_bus(ram), cpu(cpu_bus)
{
}
 
void Emulator::insert_cartridge(const std::string& rom_path)
{
	cartridge = Cartridge::from_ROM(rom_path);

	if(!cartridge)
	{
		std::cout<<"Error: unable to load cartridge from rom"<<std::endl;//for now
		//error handling
		return;
	}

	cpu_bus.attach_cartridge(cartridge.get());

	//for now, remove and put somewhere else later
	std::cout<<"CPU starting now"<<std::endl;
	cpu.start();
}


void Emulator::step()
{
	//for now(testing)
	cpu.step();
	//cpu.print_state();
	//std::cout<<std::endl;
}