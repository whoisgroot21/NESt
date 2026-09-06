#include<cstdint>

class Bus
{
private:

public:
	Bus();

	uint8_t read(uint8_t address);
	void write(uint8_t address, uint8_t value);
};