#include "Cartridge.hpp"

#include "mappers/TestMapper.hpp"

#include<iostream>
#include<fstream>

int Cartridge::load_ROM(const std::string& rom_path)
{
	std::ifstream is(rom_path, std::ios::binary);

	if(!is)
	{
		//error handling
		return -1;
	}

	is.seekg (0, is.end);
    size = is.tellg();
    is.seekg (0, is.beg);


    data.resize(size);
 	is.read(reinterpret_cast<char*>(data.data()), size);
 	is.close();

    if(!is)
    {
		//error handling
		return -1;
    }
	header = std::span<const uint8_t>(data.begin(), HEADER_SIZE);

	//first 16 bytes->header
	//header verification

	//0-3
	if(header[0]!=0x4E || header[1]!=0x45 || header[2]!=0x53 || header[3]!=0x1A)
	{
		//unsupported or invalid rom
		//error handling
		return -1;
	}

	//4-5
	uint8_t prg_size=header[4];
	uint8_t chr_size=header[5];



	//6
	//bit 0,1,3 pending
	
	if(header[6]&(1<<2))
		trainer = std::span<const uint8_t>{data.begin()+HEADER_SIZE, data.begin()+HEADER_SIZE+TRAINER_SIZE};

	mapper_id = (header[6]&0xF0)>>4;

	//7
	//bit 0-1 idk
	if((header[7] & 0x0C)==2)
		variant=NES2;
	else
		variant=iNES;

	mapper_id|=header[7]&0xF0;


	//8
	mapper_id|=header[8]&0x0F;
	submapper_id=(header[8]&0xF0)>>4;

	//9
	prg_size|=(header[9]&0x0F)<<8;
	chr_size|=(header[9]&0xF0)<<4;

	//8-15 idk

	//prg and chr
	prg = std::span<const uint8_t>{data.begin()+HEADER_SIZE+trainer.size(), data.begin()+HEADER_SIZE+trainer.size()+(prg_size*16*1024)};
	chr = std::span<const uint8_t>{data.begin()+HEADER_SIZE+trainer.size()+(prg_size*16*1024), data.begin()+HEADER_SIZE+trainer.size()+(prg_size*16*1024)+(chr_size*8*1024)};

	mapper = new TestMapper();

	return 0;

}