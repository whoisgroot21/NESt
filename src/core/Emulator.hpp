#pragma once

#include<string>

#include "CPUBus.hpp"
#include "CPU.hpp"
#include "RAM.hpp"
#include "Cartridge.hpp"

#define WIDTH 256
#define HEIGHT 240
#define SCALE 2


class Emulator
{
private:
	Cartridge cartridge;
	RAM ram;
	CPUBus cpu_bus;
	CPU cpu;
	//PPU_Bus ppu_bus;
	//PPU ppu;
	
	//APU apu;
	

public:
	Emulator();


	void load_ROM(const std::string& rom_path);


	void step();

};