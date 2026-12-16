#pragma once

class Mapper
{
public:
	uint8_t CPU_read() = 0;
	void CPU_write(uint8_t value) = 0;

	uint8_t PPU_read() = 0;
	void PPU_write(uint8_t value) = 0;
}