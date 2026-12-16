#include "../Mapper.hpp"

class TestMapper : public Mapper
{
public:
	uint8_t CPU_read();
	void CPU_write(uint8_t value);
	uint8_t PPU_read();
	void PPU_write(uint8_t value);
};