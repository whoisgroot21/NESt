#pragma once

#include "Mapper.hpp"

#include <cstdint>
#include <vector>
#include <span>
#include <string>
#include <memory>




/*
OKAY we had 2 options,
1. the factory is the only one that can make a cartridge, 100% immulable afterwards, the only way to switch anything in the cartridge is by making another cartridge, check how move and copy and all will work for this just in case
2. like at the start we can have a load_rom, it will load or re-load the cartridge according to the rom it reads from the file, the file and caartridge coupling idk, the factory will call the load_rom at the start, then we can call it as per our wish as many times as we want, now choose

I chose option 1
*/



class Cartridge
{
public:
	struct Data
	{
		std::span<const uint8_t> header, trainer;
		std::span<const uint8_t> prg_rom, chr_rom;
		std::vector<uint8_t> prg_ram, chr_ram;

	};

	enum class Variant
	{
		iNES,
		NES2
	};

private:


	static constexpr size_t HEADER_SIZE = 16;
	static constexpr size_t TRAINER_SIZE = 512;

	const std::vector<uint8_t> raw_data;

	Data data;

	const Variant variant;

	const std::unique_ptr<Mapper> mapper;

	//why is this here, cause putting this in mapper causes a cyclic dependency and i wont be making another mapper_factory.hpp, too much work
	static std::unique_ptr<Mapper> Mapper_from_mapper_id(uint16_t mapper_id, Cartridge::Data data);

public:

	Cartridge(std::vector<uint8_t> raw_data, Data data, Variant variant, std::unique_ptr<Mapper> mapper)
		: raw_data(std::move(raw_data)), data(std::move(data)), variant(variant), mapper(std::move(mapper)){}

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