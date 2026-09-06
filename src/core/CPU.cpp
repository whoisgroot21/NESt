#include"CPU.hpp"

CPU::CPU() :
	A(0), X(0), Y(0), S(-3),
	P(0xFF & (StatusFlags::UNUSED | StatusFlags::IRQ_DISABLE)),
	PC(0xFFFC)
{
	//
}


void CPU::step()
{
	//fetch
	//decode
	//execute
}