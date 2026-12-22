#pragma once

#include<cstdint>
#include<memory>


class Mapper
{
private:
	//

public:
	//add this id everwhere please
	//static constexpr id = x;
	
	virtual uint8_t CPU_read() = 0;
	virtual void CPU_write(uint8_t value) = 0;

	virtual uint8_t PPU_read() = 0;
	virtual void PPU_write(uint8_t value) = 0;

	virtual ~Mapper() = default;
};