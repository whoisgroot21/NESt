#pragma once

#include<string>

#include "Bus.hpp"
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
	Bus bus;
	CPU cpu;
	
	//PPU ppu;
	//APU apu;
	

public:
	Emulator();


	inline void load_ROM(const std::string& rom_path)
	{

		if(!cartridge.load_ROM(rom_path))
		{
			//error
		}
	}

	void step();

};