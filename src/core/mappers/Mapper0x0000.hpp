#include "../Mapper.hpp"

//NROM
class Mapper0x0000 final : public Mapper
{
public:
	static constexpr uint16_t id = 0;

	Mapper0x0000(Cartridge::Data& data): Mapper(id, data){}

	uint8_t CPU_read(uint16_t address);
	void CPU_write([[maybe_unused]]uint16_t address, [[maybe_unused]]uint8_t value);
	uint8_t PPU_read(uint16_t address);
	void PPU_write([[maybe_unused]]uint16_t address, [[maybe_unused]]uint8_t value);
};