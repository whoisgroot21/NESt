#pragma once

#include <cstdint>
#include<vector>
#include<span>
#include<string>


class Cartridge
{
private:
	const size_t HEADER_SIZE = 16;
	const size_t TRAINER_SIZE = 512;

	std::vector<uint8_t> data;
	size_t size;

	std::span<const uint8_t> header, trainer, prg, chr;

	enum
	{
		iNES,
		NES2
	} variant;

	uint16_t mapper;
	uint8_t submapper;

	//Mapper mapper;

	
public:
	int load_ROM(const std::string& rom_path);
};