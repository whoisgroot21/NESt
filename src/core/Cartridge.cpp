#include "Cartridge.hpp"

#include "Mapper.hpp"

#include "mappers/Mapper0x0000.hpp"
#include "mappers/Mapper0xFFFF.hpp"

#include<iostream>
#include<fstream>

Cartridge::Cartridge(std::vector<uint8_t> raw_data, Data data, Variant variant, std::unique_ptr<Mapper> mapper)
		: raw_data(std::move(raw_data)), data(std::move(data)), variant(variant), mapper(std::move(mapper)){}
Cartridge::~Cartridge() = default;

std::unique_ptr<Mapper> Cartridge::Mapper_from_mapper_id(uint16_t mapper_id, Cartridge::Data& data)
{
	switch(mapper_id)
	{
	case 0:
		return std::make_unique<Mapper0x0000>(data);
		break;
	case 0xFFFF://case -1:
		return std::make_unique<Mapper0xFFFF>(data);
		break;
	default:
		return nullptr;
	}
}

//ram assignment not done yet
std::unique_ptr<Cartridge> Cartridge::from_ROM(const std::string& rom_path)
{

	std::ifstream is(rom_path, std::ios::binary);

	if(!is)
	{
		return nullptr;
	}

	is.seekg (0, is.end);
    size_t size = is.tellg();
    is.seekg (0, is.beg);


	std::vector<uint8_t> raw_data;
    raw_data.resize(size);
 	is.read(reinterpret_cast<char*>(raw_data.data()), size);
 	is.close();

    if(!is)
    {
		return nullptr;
    }

    Cartridge::Data data;
	data.header = std::span<const uint8_t>(raw_data.begin(), HEADER_SIZE);

	//first 16 bytes->header
	//header verification

	//0-3
	if(data.header[0]!=0x4E || data.header[1]!=0x45 || data.header[2]!=0x53 || data.header[3]!=0x1A)
	{
		//unsupported or invalid rom
		//error handling
		return nullptr;
	}

	//4-5
	uint8_t prg_size=data.header[4];
	uint8_t chr_size=data.header[5];



	uint16_t mapper_id = 0;
	uint8_t submapper_id = 0;

	//6
	//bit 0,1,3 pending
	
	if(data.header[6]&(1<<2))
		data.trainer = std::span<const uint8_t>{raw_data.begin()+HEADER_SIZE, raw_data.begin()+HEADER_SIZE+TRAINER_SIZE};

	mapper_id = (data.header[6]&0xF0)>>4;

	Variant variant;
	//7
	//bit 0-1 idk
	if((data.header[7] & 0x0C)==2)
		variant=Variant::NES2;
	else
		variant=Variant::iNES;
	
	mapper_id|=data.header[7]&0xF0;

	//8
	mapper_id|=data.header[8]&0x0F;
	submapper_id=(data.header[8]&0xF0)>>4;

	//9
	prg_size|=(data.header[9]&0x0F)<<8;
	chr_size|=(data.header[9]&0xF0)<<4;

	//8-15 idk

	//prg and chr
	data.prg_rom = std::span<const uint8_t>{raw_data.begin()+HEADER_SIZE+data.trainer.size(), raw_data.begin()+HEADER_SIZE+data.trainer.size()+(prg_size*16*1024)};
	data.chr_rom = std::span<const uint8_t>{raw_data.begin()+HEADER_SIZE+data.trainer.size()+(prg_size*16*1024), raw_data.begin()+HEADER_SIZE+data.trainer.size()+(prg_size*16*1024)+(chr_size*8*1024)};

	auto mapper = Mapper_from_mapper_id(mapper_id, data);

	//check and make sure if it actually moving and not copying silently
	auto cartridge = std::make_unique<Cartridge>(std::move(raw_data), std::move(data), variant, std::move(mapper));

	return cartridge;
}



	
inline uint8_t Cartridge::CPU_read(uint16_t address)
{
	return mapper->CPU_read(address);
}

inline void Cartridge::CPU_write(uint16_t address, uint8_t value)
{
	return mapper->CPU_write(address, value);
}

inline uint8_t Cartridge::PPU_read(uint16_t address)
{
	return mapper->PPU_read(address);
}

inline void Cartridge::PPU_write(uint16_t address, uint8_t value)
{
	return mapper->PPU_write(address, value);
}