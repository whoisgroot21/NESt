#pragma once

#include "Mapper.hpp"

#include <cstdint>
#include <vector>
#include <span>
#include <string>
#include <memory>




class Cartridge
{
public:
	struct Data
	{
		std::span<const uint8_t> header, trainer;
		std::span<const uint8_t> prg_rom, chr_rom;
		std::vector<uint8_t> prg_ram, chr_ram;

	};

private:
	Cartridge() = default;

	static constexpr size_t HEADER_SIZE = 16;
	static constexpr size_t TRAINER_SIZE = 512;

	std::vector<uint8_t> raw_data;

	Data data;

	enum class Variant
	{
		iNES,
		NES2
	} variant;

	uint16_t mapper_id;
	uint8_t submapper_id;

	std::unique_ptr<Mapper> mapper;

	//why is this static?? i mean some extra coupling wont hurt and it kinda makes sense to make it non static
	//why is this here, cause putting this in mapper causes a cyclic dependency and i wont be making another mapper_factory.hpp, too much work
	static std::unique_ptr<Mapper> Mapper_from_mapper_id(uint16_t mapper_id, Cartridge::Data data);

public:

	static std::unique_ptr<Cartridge> from_ROM(const std::string& rom_path);

	
	inline uint8_t CPU_read(uint16_t address)
	{
		return mapper->CPU_read(address);
	}

	inline void CPU_write(uint16_t address, uint8_t value)
	{
		return mapper->CPU_write(address, value);
	}

	inline uint8_t PPU_read(uint16_t address)
	{
		return mapper->PPU_read(address);
	}

	inline void PPU_write(uint16_t address, uint8_t value)
	{
		return mapper->PPU_write(address, value);
	}

};