#include<cstdint>

enum StatusFlags
{
	CARRY = 1 << 0,
	ZERO = 1 << 1,
	IRQ_DISABLE = 1 << 2,
	DECIMAL = 1 << 3,
	BREAK = 1 << 4,
	UNUSED = 1 << 5,
	OVERFLOW = 1 << 6,
	NEGETIVE = 1 << 7
};

class CPU
{
private:
	//nope
	uint8_t A, X, Y;

	uint8_t S;
	
	uint16_t PC;

	uint8_t P;
	
	//or a bitfield struct
	/*
	struct
	{
		int CARRY:1;
		...

	} P;
	*/

public:
	CPU();

	void step();

};