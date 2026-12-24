#include "Cartridge.hpp"

#include "Mapper.hpp"

#include "mappers/Mapper0x0000.hpp"
#include "mappers/Mapper0xFFFF.hpp"

#include<iostream>
#include<fstream>

Cartridge::Cartridge(std::vector<uint8_t> raw_data, Data data, ROMFormat format, uint16_t mapper_id)
		: raw_data(std::move(raw_data)), data(std::move(data)), format(format), mapper(std::move(Mapper_from_mapper_id(mapper_id, this->data))){}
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

std::unique_ptr<Cartridge> Cartridge::from_ROM(const std::string& rom_path)
{

	std::ifstream is(rom_path, std::ios::binary);

	if(!is)
	{
		//error handling required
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
    	//error handling required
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
	uint8_t prg_rom_size_lsb = data.header[4];
	uint8_t chr_rom_size_lsb = data.header[5];



	uint16_t mapper_id = 0;
	uint8_t submapper_id = 0;

	//6
	//bit 0,1,3 pending
	
	if(data.header[6]&(1<<2))
		data.trainer = std::span<const uint8_t>{raw_data.begin()+HEADER_SIZE, raw_data.begin()+HEADER_SIZE+TRAINER_SIZE};

	mapper_id = (data.header[6]&0xF0)>>4;

	ROMFormat format;
	//7
	//bit 0-1 idk
	if((data.header[7] & 0x0C)==2)
		format=ROMFormat::NES2;
	else
		format=ROMFormat::iNES;
	
	mapper_id|=data.header[7]&0xF0;

	//8
	mapper_id|=data.header[8]&0x0F;
	submapper_id=(data.header[8]&0xF0)>>4;

	//9
	uint8_t prg_rom_size_msb = (data.header[9]&0x0F);
	uint8_t chr_rom_size_msb = (data.header[9]&0xF0)>>4;


	//prg and chr
	size_t prg_rom_size = 0;
	if(prg_rom_size_msb==0xF)
	{
		uint8_t m = prg_rom_size_lsb & 0b11;
		uint8_t e = prg_rom_size_lsb>>2;
		prg_rom_size = (1<<e)*(m*2+1);
	}
	else prg_rom_size = (prg_rom_size_lsb | (prg_rom_size_msb<<8))*16*1024;

	size_t chr_rom_size = 0;
	if(chr_rom_size_msb==0xF)
	{
		uint8_t m = chr_rom_size_lsb & 0b11;
		uint8_t e = chr_rom_size_lsb>>2;
		chr_rom_size = (1<<e)*(m*2+1);
	}
	else chr_rom_size = (chr_rom_size_lsb | (chr_rom_size_lsb<<8))*8*1024;
	
	data.prg_rom = std::span<const uint8_t>{raw_data.begin()+HEADER_SIZE+data.trainer.size(), raw_data.begin()+HEADER_SIZE+data.trainer.size()+prg_rom_size};
	data.chr_rom = std::span<const uint8_t>{raw_data.begin()+HEADER_SIZE+data.trainer.size()+prg_rom_size, raw_data.begin()+HEADER_SIZE+data.trainer.size()+prg_rom_size+chr_rom_size};


	//10
	size_t prg_ram_size = 64<<data.header[10]&&0x0F;
	size_t prg_nvram_size = 64<<(data.header[10]&&0xF0>>4);
	//no prg_nvram as of now

	data.prg_ram.resize(prg_ram_size);


	//11
	size_t chr_ram_size = 64<<data.header[11]&&0x0F;
	size_t chr_nvram_size = 64<<(data.header[11]&&0xF0>>4);
	//no chr_nvram as of now
	
	data.chr_ram.resize(chr_ram_size);

	//12-15 idk

	//check and make sure if it actually moving and not copying silently
	auto cartridge = std::make_unique<Cartridge>(std::move(raw_data), std::move(data), format, mapper_id);

	if(!cartridge->mapper) cartridge=nullptr;

	return cartridge;
}