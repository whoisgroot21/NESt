#pragma once

#include "../Mapper.hpp"

//TestMapper
class Mapper0xFFFF final : public Mapper
{
public:
	static constexpr uint16_t id = 0xFFFF;//-1;

	Mapper0xFFFF(Cartridge::Data& data): Mapper(id, data){}

	uint8_t CPU_read([[maybe_unused]]uint16_t address);
	void CPU_write([[maybe_unused]]uint16_t address, [[maybe_unused]]uint8_t value);
	uint8_t PPU_read([[maybe_unused]]uint16_t address);
	void PPU_write([[maybe_unused]]	uint16_t address, [[maybe_unused]]uint8_t value);
};