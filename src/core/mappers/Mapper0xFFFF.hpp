#pragma once

#include "../Mapper.hpp"

//TestMapper
//make final
class Mapper0xFFFF final : public Mapper
{
public:
	static constexpr uint16_t id = -1;
	uint8_t CPU_read();
	void CPU_write(uint8_t value);
	uint8_t PPU_read();
	void PPU_write(uint8_t value);
};