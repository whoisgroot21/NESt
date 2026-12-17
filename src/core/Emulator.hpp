#pragma once

#include<string>
#include<memory>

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

	RAM ram;
	CPUBus cpu_bus;
	CPU cpu;
	//PPU_Bus ppu_bus;
	//PPU ppu;
	
	//APU apu;

	
	std::unique_ptr<Cartridge> cartridge = nullptr;	

public:
	Emulator();


	void insert_cartridge(const std::string& rom_path);


	void step();

};