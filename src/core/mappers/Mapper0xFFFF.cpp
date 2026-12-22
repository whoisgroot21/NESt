#include "Mapper0xFFFF.hpp"

uint8_t Mapper0xFFFF::CPU_read([[maybe_unused]]uint16_t address){return 0;}
void Mapper0xFFFF::CPU_write([[maybe_unused]]uint16_t address, [[maybe_unused]]uint8_t value){}
uint8_t Mapper0xFFFF::PPU_read([[maybe_unused]]uint16_t address){return 0;}
void Mapper0xFFFF::PPU_write([[maybe_unused]]uint16_t address, [[maybe_unused]]uint8_t value){}