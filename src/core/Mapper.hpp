
#pragma once

#include<cstdint>
#include<memory>


class Mapper
{
private:
	const uint16_t id_;

protected:
	Mapper(uint16_t id): id_(id){}
public:

	inline uint16_t get_id() const {return id_;}

	//uint8_t submapper;
	
	
	virtual uint8_t CPU_read(uint16_t address) = 0;
	virtual void CPU_write(uint16_t address, uint8_t value) = 0;

	virtual uint8_t PPU_read(uint16_t address) = 0;
	virtual void PPU_write(uint16_t address, uint8_t value) = 0;

	virtual ~Mapper() = default;
};