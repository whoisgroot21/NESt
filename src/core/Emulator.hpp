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
	CPU cpu;
	RAM ram;
	//PPU ppu;
	//APU apu;
	Cartridge cartridge;
	Bus bus;

public:
	Emulator();

	void loadROM(const std::string& rom_path);

	void step();

};