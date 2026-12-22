#include "Cartridge.hpp"

#include "Mapper.hpp"

#include "mappers/Mapper0x0000.hpp"
#include "mappers/Mapper0xFFFF.hpp"

#include<iostream>
#include<fstream>

std::unique_ptr<Mapper> Cartridge::Mapper_from_mapper_id(uint16_t mapper_id, Cartridge::Data data)
{
	switch(mapper_id)
	{
	case 0:
		return std::make_unique<Mapper0x0000>();
		break;
	case 0xFFFF://case -1:
		return std::make_unique<Mapper0xFFFF>();
		break;
	}
	return nullptr;
}

//ram assignment not done yet
std::unique_ptr<Cartridge> Cartridge::from_ROM(const std::string& rom_path)
{
	auto cartridge = std::unique_ptr<Cartridge>(new Cartridge());

	std::ifstream is(rom_path, std::ios::binary);

	if(!is)
	{
		//error handling
		return nullptr;
	}

	is.seekg (0, is.end);
    size_t size = is.tellg();
    is.seekg (0, is.beg);


    cartridge->raw_data.resize(size);
 	is.read(reinterpret_cast<char*>(cartridge->raw_data.data()), size);
 	is.close();

    if(!is)
    {
		//error handling
		return nullptr;
    }
	cartridge->data.header = std::span<const uint8_t>(cartridge->raw_data.begin(), HEADER_SIZE);

	//first 16 bytes->header
	//header verification

	//0-3
	if(cartridge->data.header[0]!=0x4E || cartridge->data.header[1]!=0x45 || cartridge->data.header[2]!=0x53 || cartridge->data.header[3]!=0x1A)
	{
		//unsupported or invalid rom
		//error handling
		return nullptr;
	}

	//4-5
	uint8_t prg_size=cartridge->data.header[4];
	uint8_t chr_size=cartridge->data.header[5];



	uint16_t mapper_id = 0;
	uint8_t submapper_id = 0;

	//6
	//bit 0,1,3 pending
	
	if(cartridge->data.header[6]&(1<<2))
		cartridge->data.trainer = std::span<const uint8_t>{cartridge->raw_data.begin()+HEADER_SIZE, cartridge->raw_data.begin()+HEADER_SIZE+TRAINER_SIZE};

	mapper_id = (cartridge->data.header[6]&0xF0)>>4;

	//7
	//bit 0-1 idk
	if((cartridge->data.header[7] & 0x0C)==2)
		cartridge->variant=Variant::NES2;
	else
		cartridge->variant=Variant::iNES;

	mapper_id|=cartridge->data.header[7]&0xF0;


	//8
	mapper_id|=cartridge->data.header[8]&0x0F;
	submapper_id=(cartridge->data.header[8]&0xF0)>>4;

	//9
	prg_size|=(cartridge->data.header[9]&0x0F)<<8;
	chr_size|=(cartridge->data.header[9]&0xF0)<<4;

	//8-15 idk

	//prg and chr
	cartridge->data.prg_rom = std::span<const uint8_t>{cartridge->raw_data.begin()+HEADER_SIZE+cartridge->data.trainer.size(), cartridge->raw_data.begin()+HEADER_SIZE+cartridge->data.trainer.size()+(prg_size*16*1024)};
	cartridge->data.chr_rom = std::span<const uint8_t>{cartridge->raw_data.begin()+HEADER_SIZE+cartridge->data.trainer.size()+(prg_size*16*1024), cartridge->raw_data.begin()+HEADER_SIZE+cartridge->data.trainer.size()+(prg_size*16*1024)+(chr_size*8*1024)};

	//uncomment and fix
	//cartridge->mapper = Mapper_from_mapper_id(mapper_id, cartridge->data);
	
	//tesing
	//auto m = Mapper_from_mapper_id(0, cartridge->data);
	//auto b = Mapper_from_mapper_id(m->id, cartridge->data);

	return cartridge;
}