#pragma once

#include "Mapper.hpp"

#include <cstdint>
#include <vector>
#include <span>
#include <string>
#include <memory>




class Cartridge
{
private:
	Cartridge() = default;

	static const size_t HEADER_SIZE = 16;
	static const size_t TRAINER_SIZE = 512;

	std::vector<uint8_t> data;
	size_t size;

	std::span<const uint8_t> header, trainer, prg, chr;

	enum
	{
		iNES,
		NES2
	} variant;

	uint16_t mapper_id;
	uint8_t submapper_id;

	Mapper* mapper;

	
public:

	static std::unique_ptr<Cartridge> from_ROM(const std::string& rom_path);

	
	inline uint8_t CPU_read()
	{
		return mapper->CPU_read();
	}

	inline void CPU_write(uint8_t value)
	{
		return mapper->CPU_write(value);
	}

	inline uint8_t PPU_read()
	{
		return mapper->PPU_read();
	}

	inline void PPU_write(uint8_t value)
	{
		return mapper->PPU_write(value);
	}

};