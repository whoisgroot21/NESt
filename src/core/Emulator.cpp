#include"Emulator.hpp"

Emulator::Emulator()
{
	//
}

//inline 
void Emulator::loadROM(const std::string& rom_path)
{
	cartridge.loadROM(rom_path);
}


void Emulator::step()
{
	//
}