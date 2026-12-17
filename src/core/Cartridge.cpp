#include "Cartridge.hpp"

#include "mappers/TestMapper.hpp"

#include<iostream>
#include<fstream>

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
    cartridge->size = is.tellg();
    is.seekg (0, is.beg);


    cartridge->data.resize(cartridge->size);
 	is.read(reinterpret_cast<char*>(cartridge->data.data()), cartridge->size);
 	is.close();

    if(!is)
    {
		//error handling
		return nullptr;
    }
	cartridge->header = std::span<const uint8_t>(cartridge->data.begin(), HEADER_SIZE);

	//first 16 bytes->header
	//header verification

	//0-3
	if(cartridge->header[0]!=0x4E || cartridge->header[1]!=0x45 || cartridge->header[2]!=0x53 || cartridge->header[3]!=0x1A)
	{
		//unsupported or invalid rom
		//error handling
		return nullptr;
	}

	//4-5
	uint8_t prg_size=cartridge->header[4];
	uint8_t chr_size=cartridge->header[5];



	//6
	//bit 0,1,3 pending
	
	if(cartridge->header[6]&(1<<2))
		cartridge->trainer = std::span<const uint8_t>{cartridge->data.begin()+HEADER_SIZE, cartridge->data.begin()+HEADER_SIZE+TRAINER_SIZE};

	cartridge->mapper_id = (cartridge->header[6]&0xF0)>>4;

	//7
	//bit 0-1 idk
	if((cartridge->header[7] & 0x0C)==2)
		cartridge->variant=NES2;
	else
		cartridge->variant=iNES;

	cartridge->mapper_id|=cartridge->header[7]&0xF0;


	//8
	cartridge->mapper_id|=cartridge->header[8]&0x0F;
	cartridge->submapper_id=(cartridge->header[8]&0xF0)>>4;

	//9
	prg_size|=(cartridge->header[9]&0x0F)<<8;
	chr_size|=(cartridge->header[9]&0xF0)<<4;

	//8-15 idk

	//prg and chr
	cartridge->prg = std::span<const uint8_t>{cartridge->data.begin()+HEADER_SIZE+cartridge->trainer.size(), cartridge->data.begin()+HEADER_SIZE+cartridge->trainer.size()+(prg_size*16*1024)};
	cartridge->chr = std::span<const uint8_t>{cartridge->data.begin()+HEADER_SIZE+cartridge->trainer.size()+(prg_size*16*1024), cartridge->data.begin()+HEADER_SIZE+cartridge->trainer.size()+(prg_size*16*1024)+(chr_size*8*1024)};

	cartridge->mapper = new TestMapper();

	return cartridge;
}