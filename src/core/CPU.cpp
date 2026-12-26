#include"CPU.hpp"

#include<bit>

#include <print>

CPU::CPU(CPUBus& bus)
	: bus(bus)
{
	start();
}

void CPU::start()
{
	A = X = Y = 0;
	SP=-3;
	P = 0xFF & (StatusFlags::UNUSED | StatusFlags::IRQ_DISABLE);

	constexpr uint16_t RESET_VECTOR = 0xFFFC;//put this in hpp maybe

	PC = 0;
	PC = (bus.read(RESET_VECTOR+1)<<8) | bus.read(RESET_VECTOR);

	current_instr=opcode_table[0xEA];//for now
}

void CPU::reset()
{
	SP-=3;
	P|=StatusFlags::IRQ_DISABLE;
	
	//PC = 0;
	//PC = (bus.read(RESET_VECTOR+1)<<8) | bus.read(RESET_VECTOR);
}

void CPU::step()
{
	if(current_instr.cycles<=0)
	{
		uint8_t opcode = bus.read(PC);
			
		//for now for debugging
		std::println("Opcode: {:0x}", (int)opcode);
		
		PC++;
		current_instr = opcode_table[opcode];
		if(!current_instr.operation)
		{
			//invalid opcode
			//or currently unsupported
			//for now
			std::println("Error: invalid opcode");
		}
		(this->*current_instr.operation)();
		PC+=get_bytes(current_instr.addressing_mode);
		//PC+=current_instr.size;

		
	}
	current_instr.cycles--;
	
}


uint8_t CPU::fetch_operand()
{
	switch(current_instr.addressing_mode)
	{

	case AddressingMode::IMPLIED:
		return 0;

	case AddressingMode::ACCUMULATOR:
		return A;

	case AddressingMode::IMMEDIATE:
		return bus.read(PC);

	case AddressingMode::ABSOLUTE: 
		return bus.read(((uint16_t)bus.read(PC+1)<<8) | bus.read(PC));

	case AddressingMode::RELATIVE:
		return bus.read(PC+1+bus.read(PC));

	case AddressingMode::ZERO_PAGE: 
		return bus.read(bus.read(PC));

	case AddressingMode::INDIRECT: {
		uint16_t addr = (bus.read(PC+1)<<8) | bus.read(PC);
		if((addr&0x00FF)==0xFF) return bus.read(bus.read(addr&0xFF00)<<8) | bus.read(addr);
		else return bus.read((bus.read(addr+1)<<8) | bus.read(addr));
		
	}

	case AddressingMode::ZERO_PAGE_INDEXED_X:
		return bus.read(((uint16_t)bus.read(PC)+X)&0xFF);

	case AddressingMode::ZERO_PAGE_INDEXED_Y:
		return bus.read(((uint16_t)bus.read(PC)+Y)&0xFF);

	case AddressingMode::ABSOLUTE_INDEXED_X:
		return bus.read((((uint16_t)bus.read(PC+1)<<8) | bus.read(PC))+X);

	case AddressingMode::ABSOLUTE_INDEXED_Y:
		return bus.read((((uint16_t)bus.read(PC+1)<<8) | bus.read(PC))+Y);

	case AddressingMode::INDEXED_INDIRECT: {
		uint16_t t = bus.read(PC);
		return bus.read(bus.read((t + X) % 256) + bus.read((t + X + 1) % 256) * 256);
	}

	case AddressingMode::INDIRECT_INDEXED: {
		uint16_t t = bus.read(PC);
		return bus.read(bus.read(t) + bus.read((t + 1) % 256) * 256 + Y);
	}

	default :
		return 0;
	}

	return 0;
}

void CPU::write_memory(uint8_t value)
{
	
	switch(current_instr.addressing_mode)
	{

	case AddressingMode::IMPLIED:
		return;

	case AddressingMode::ACCUMULATOR: {
		A=value;
		return;
	}

	case AddressingMode::IMMEDIATE:
		return;

	case AddressingMode::ABSOLUTE:
		bus.write(((uint16_t)bus.read(PC+1)<<8) | bus.read(PC), value);
		return;

	case AddressingMode::RELATIVE:
		bus.write(PC+1+bus.read(PC), value);
		return;

	case AddressingMode::ZERO_PAGE:
		bus.write(bus.read(PC), value);
		return;

	case AddressingMode::INDIRECT:  {
		uint16_t addr = (bus.read(PC+1)<<8) | bus.read(PC);
		return bus.write((bus.read(addr+1)<<8) | bus.read(addr), value);
	}
	
	case AddressingMode::ZERO_PAGE_INDEXED_X:
		return bus.write(((uint16_t)bus.read(PC)+X)&0xFF, value);
	
	case AddressingMode::ZERO_PAGE_INDEXED_Y:
		return bus.write(((uint16_t)bus.read(PC)+Y)&0xFF, value);
	
	case AddressingMode::ABSOLUTE_INDEXED_X:
		return bus.write((((uint16_t)bus.read(PC+1)<<8) | bus.read(PC))+X, value);
	
	case AddressingMode::ABSOLUTE_INDEXED_Y:
		return bus.write((((uint16_t)bus.read(PC+1)<<8) | bus.read(PC))+Y, value);

	case AddressingMode::INDEXED_INDIRECT: {
		uint16_t t = bus.read(PC);
		return bus.write(bus.read((t + X) % 256) + bus.read((t + X + 1) % 256) * 256, value);

	}
			
	case AddressingMode::INDIRECT_INDEXED: {
		uint16_t t = bus.read(PC);
		return bus.write(bus.read(t) + bus.read((t + 1) % 256) * 256 + Y, value);
	}
		
	
	default:
		return;
	}
	
}




void CPU::nop(){}

void CPU::clc()
{
	P &= (~StatusFlags::CARRY);
}

void CPU::sec()
{
	P |= StatusFlags::CARRY;
}


void CPU::cld()
{
	P &= (~StatusFlags::DECIMAL);
}

void CPU::sed()
{
	P |= StatusFlags::DECIMAL;
}


void CPU::cli()
{
	P &= (~StatusFlags::IRQ_DISABLE);
}


void CPU::sei()
{
	P |= StatusFlags::IRQ_DISABLE;
}


void CPU::clv()
{
	P &= (~StatusFlags::OVERFLOW);
}


void CPU::inc()
{
	uint8_t operand = fetch_operand();
	operand++;
	P&=~(StatusFlags::ZERO | StatusFlags::NEGATIVE);
	if(!operand) P|=StatusFlags::ZERO;
	if(operand & (1<<7)) P|=StatusFlags::NEGATIVE;
	write_memory(operand);

}

void CPU::dec()
{
	uint8_t operand = fetch_operand();
	operand--;
	P&=~(StatusFlags::ZERO | StatusFlags::NEGATIVE);
	if(!operand) P|=StatusFlags::ZERO;
	if(operand & (1<<7)) P|=StatusFlags::NEGATIVE;
	write_memory(operand);
}

void CPU::inx()
{
	X++;
	P&=~(StatusFlags::ZERO | StatusFlags::NEGATIVE);
	if(!X) P|=StatusFlags::ZERO;
	if(X & (1<<7)) P|=StatusFlags::NEGATIVE;

}

void CPU::dex()
{
	X--;
	P&=~(StatusFlags::ZERO | StatusFlags::NEGATIVE);
	if(!X) P|=StatusFlags::ZERO;
	if(X & (1<<7)) P|=StatusFlags::NEGATIVE;

}

void CPU::iny()
{
	Y++;
	P&=~(StatusFlags::ZERO | StatusFlags::NEGATIVE);
	if(!Y) P|=StatusFlags::ZERO;
	if(Y & (1<<7)) P|=StatusFlags::NEGATIVE;

}

void CPU::dey()
{
	Y--;
	P&=~(StatusFlags::ZERO | StatusFlags::NEGATIVE);
	if(!Y) P|=StatusFlags::ZERO;
	if(Y & (1<<7)) P|=StatusFlags::NEGATIVE;

}

void CPU::adc()
{
	uint8_t operand = fetch_operand();

	uint16_t t = A+operand+((P&StatusFlags::CARRY)!=0);

	P&=~(StatusFlags::CARRY | StatusFlags::ZERO | StatusFlags::OVERFLOW | StatusFlags::NEGATIVE);

	if(t>0xFF) P|=StatusFlags::CARRY;
	
	uint8_t r = t;

	if(r==0) P|=StatusFlags::ZERO;
	if((r&(1<<7))&(r^A)&(r^operand)) P|=StatusFlags::OVERFLOW;
	if(r&(1<<7))P|=StatusFlags::NEGATIVE;
	A=r;


}

void CPU::sbc()
{

	uint8_t operand = fetch_operand();

	uint16_t t = A-operand-((P&StatusFlags::CARRY)==0);

	P&=~(StatusFlags::CARRY | StatusFlags::ZERO | StatusFlags::OVERFLOW | StatusFlags::NEGATIVE);

	if(A >= operand + ((P & StatusFlags::CARRY) == 0)) P|=StatusFlags::CARRY;
	
	uint8_t r = t;

	if(!r) P|=StatusFlags::ZERO;
	if((r&(1<<7))&(r^A)&(r^(~operand))) P|=StatusFlags::OVERFLOW;
	if(r&(1<<7))P|=StatusFlags::NEGATIVE;
	A=r;
}


void CPU::asl()
{
	uint8_t operand = fetch_operand();

	P&=~StatusFlags::CARRY;
	if(operand & (1<<7))P|=StatusFlags::CARRY;
	
	operand <<= 1;

	P&=~StatusFlags::ZERO;
	if(!operand) P|=StatusFlags::ZERO;

	P&=~StatusFlags::NEGATIVE;
	if(operand & (1<<7)) P|=StatusFlags::NEGATIVE;

	write_memory(operand);
}

void CPU::lsr()
{
	uint8_t operand = fetch_operand();

	P&=~StatusFlags::CARRY;
	if(operand & 1)P|=StatusFlags::CARRY;
	
	operand >>= 1;

	P&=~StatusFlags::ZERO;
	if(!operand) P|=StatusFlags::ZERO;

	P&=~StatusFlags::NEGATIVE;

	write_memory(operand);
}

void CPU::rol()
{
	uint8_t operand = fetch_operand();

	uint8_t c = (P & StatusFlags::CARRY)!=0;

	P&=~StatusFlags::CARRY;
	if(operand & (1<<7))P|=StatusFlags::CARRY;
	
	operand <<= 1;
	operand |= c;

	P&=~StatusFlags::ZERO;
	if(!operand) P|=StatusFlags::ZERO;

	P&=~StatusFlags::NEGATIVE;
	if(operand & (1<<7)) P|=StatusFlags::NEGATIVE;

	write_memory(operand);
}

void CPU::ror()
{
	uint8_t operand = fetch_operand();

	uint8_t c = (P & StatusFlags::CARRY)!=0;

	P&=~StatusFlags::CARRY;
	if(operand & 1)P|=StatusFlags::CARRY;
	
	operand >>= 1;

	operand |= c<<7;

	P&=~StatusFlags::ZERO;
	if(!operand) P|=StatusFlags::ZERO;

	P&=~StatusFlags::NEGATIVE;

	write_memory(operand);

}

void CPU::anda()
{
	A = A & fetch_operand();
	P&=~StatusFlags::ZERO;
	if(!A) P|=StatusFlags::ZERO;
	P&=~StatusFlags::NEGATIVE;
	if(A&(1<<7)) P|=StatusFlags::NEGATIVE;
}

void CPU::ora()
{
	A = A | fetch_operand();
	P&=~StatusFlags::ZERO;
	if(!A) P|=StatusFlags::ZERO;
	P&=~StatusFlags::NEGATIVE;
	if(A&(1<<7)) P|=StatusFlags::NEGATIVE;
}

void CPU::eor()
{
	A = A ^ fetch_operand();
	P&=~StatusFlags::ZERO;
	if(!A) P|=StatusFlags::ZERO;
	P&=~StatusFlags::NEGATIVE;
	if(A&(1<<7)) P|=StatusFlags::NEGATIVE;
}

void CPU::bit()
{
	uint8_t t = A & fetch_operand();

	P&=~StatusFlags::ZERO;
	if(!t) P|=StatusFlags::ZERO;
	P&=~StatusFlags::OVERFLOW;
	if(t&(1<<6)) P|=StatusFlags::OVERFLOW;
	P&=~StatusFlags::NEGATIVE;
	if(t&(1<<7)) P|=StatusFlags::NEGATIVE;
}



void CPU::cmp()
{
	uint8_t operand = fetch_operand();
	uint8_t t = A - operand;

	P&=~StatusFlags::ZERO;
	if(!t) P|=StatusFlags::ZERO;
	P&=~StatusFlags::CARRY;
	if(A>=operand) P|=StatusFlags::CARRY;
	P&=~StatusFlags::NEGATIVE;
	if(t&(1<<7)) P|=StatusFlags::NEGATIVE;
}

void CPU::cpx()
{
	uint8_t operand = fetch_operand();
	uint8_t t = X - operand;

	P&=~StatusFlags::ZERO;
	if(!t) P|=StatusFlags::ZERO;
	P&=~StatusFlags::CARRY;
	if(X>=operand) P|=StatusFlags::CARRY;
	P&=~StatusFlags::NEGATIVE;
	if(t&(1<<7)) P|=StatusFlags::NEGATIVE;
}

void CPU::cpy()
{
	uint8_t operand = fetch_operand();
	uint8_t t = Y - operand;

	P&=~StatusFlags::ZERO;
	if(!t) P|=StatusFlags::ZERO;
	P&=~StatusFlags::CARRY;
	if(Y>=operand) P|=StatusFlags::CARRY;
	P&=~StatusFlags::NEGATIVE;
	if(t&(1<<7)) P|=StatusFlags::NEGATIVE;
}



void CPU::lda()
{
	A = fetch_operand();
	P&=~StatusFlags::ZERO;
	if(!A) P|=StatusFlags::ZERO;
	P&=~StatusFlags::NEGATIVE;
	if(A&(1<<7)) P|=StatusFlags::NEGATIVE;
}

void CPU::sta()
{
	write_memory(A);
}

void CPU::ldx()
{
	X = fetch_operand();
	P&=~StatusFlags::ZERO;
	if(!X) P|=StatusFlags::ZERO;
	P&=~StatusFlags::NEGATIVE;
	if(X&(1<<7)) P|=StatusFlags::NEGATIVE;
}

void CPU::stx()
{
	write_memory(X);
}

void CPU::ldy()
{
	Y = fetch_operand();
	P&=~StatusFlags::ZERO;
	if(!Y) P|=StatusFlags::ZERO;
	P&=~StatusFlags::NEGATIVE;
	if(Y&(1<<7)) P|=StatusFlags::NEGATIVE;
}

void CPU::sty()
{
	write_memory(Y);
}


void CPU::tax()
{
	X=A;

	P&=~(StatusFlags::ZERO | StatusFlags::NEGATIVE);
	if(A==0) P |= StatusFlags::ZERO;
	if(A&(1<<7)) P |= StatusFlags::NEGATIVE;
}

void CPU::txa()
{
	A=X;
	if(A==0) P |= StatusFlags::ZERO;
	if(A&(1<<7)) P |= StatusFlags::NEGATIVE;
}

void CPU::tay()
{
	Y=A;
	if(A==0) P |= StatusFlags::ZERO;
	if(A&(1<<7)) P |= StatusFlags::NEGATIVE;
}

void CPU::tya()
{
	A=Y;
	if(A==0) P |= StatusFlags::ZERO;
	if(A&(1<<7)) P |= StatusFlags::NEGATIVE;
}

void CPU::txs()
{
	SP = X;
}

void CPU::tsx()
{
	X = SP;
	if(X==0) P |= StatusFlags::ZERO;
	if(X&(1<<7)) P |= StatusFlags::NEGATIVE;
}


void CPU::pha()
{
	bus.write(0x0100 | SP, A);
	SP--;
}

void CPU::pla()
{
	SP++;
	A = bus.read(0x0100 | SP);

	P&=~StatusFlags::CARRY;
	if(A==0) P|=StatusFlags::CARRY;
	P&=~StatusFlags::NEGATIVE;
	if(A&(1<<7)) P|=StatusFlags::NEGATIVE;
	
}

void CPU::php()
{
	bus.write(0x0100 | SP, P|StatusFlags::BREAK|StatusFlags::UNUSED);
	SP--;
}

void CPU::plp()
{
	SP++;
	uint8_t t = bus.read(0x0100 | SP);
	P &= (StatusFlags::BREAK | StatusFlags::UNUSED);
	P |= (~(StatusFlags::BREAK | StatusFlags::UNUSED))&t;
	
	//OR
	//P = (t & ~(StatusFlags::BREAK | StatusFlags::UNUSED)) | StatusFlags::UNUSED;
	
	//some irq thing also
}

void CPU::jmp()
{

	uint16_t addr;
	if(current_instr.addressing_mode==AddressingMode::ABSOLUTE)
		addr = (bus.read(PC+1)<<8)|bus.read(PC);
	else if(current_instr.addressing_mode==AddressingMode::INDIRECT)
	{
		uint8_t t = (bus.read(PC+1)<<8) | bus.read(PC);
		if((t&0x00FF)==0xFF) addr = (bus.read(t&0xFF00)<<8) | bus.read(t);
		else addr = (bus.read(t+1)<<8) | bus.read(t);
	}
	else return;

	PC=addr;
}


void CPU::jsr()
{
	bus.write(0x0100 | SP, (0xFF00 & (PC+2))>>8);
	SP--;
	bus.write(0x0100 | SP, 0x00FF & (PC+2));
	SP--;
}

void CPU::rts()
{
	PC=0;
	SP++;
	PC |= bus.read(0x0100 | SP)<<8;
	SP++;
	PC |= bus.read(0x0100 | SP)<<8;
	PC++;
	
}





void CPU::beq()
{
	if(P&StatusFlags::ZERO)
		PC+=std::bit_cast<int8_t>(bus.read(PC));
}

void CPU::bne()
{
	if(!(P&StatusFlags::ZERO))
		PC+=std::bit_cast<int8_t>(bus.read(PC));
}

void CPU::bpl()
{
	if(!(P&StatusFlags::NEGATIVE))
		PC+=std::bit_cast<int8_t>(bus.read(PC));
}

void CPU::bmi()
{
	if(P&StatusFlags::NEGATIVE)
		PC+=std::bit_cast<int8_t>(bus.read(PC));
}

void CPU::bcc()
{
	if(!(P&StatusFlags::CARRY))
		PC+=std::bit_cast<int8_t>(bus.read(PC));
}

void CPU::bcs()
{
	if(P&StatusFlags::CARRY)
		PC+=std::bit_cast<int8_t>(bus.read(PC));
}

void CPU::bvc()
{
	if(!(P&StatusFlags::OVERFLOW))
		PC+=std::bit_cast<int8_t>(bus.read(PC));
}

void CPU::bvs()
{
	if(P&StatusFlags::OVERFLOW)
		PC+=std::bit_cast<int8_t>(bus.read(PC));
}



void CPU::brk()
{
	bus.write(0x0100 | SP, (0xFF00 & (PC+2))>>8);
	SP--;
	bus.write(0x0100 | SP, 0x00FF & (PC+2));
	SP--;
	bus.write(0x0100 | SP, P|StatusFlags::BREAK|StatusFlags::UNUSED);
	SP--;
	constexpr uint16_t INTERRUPT_VECTOR = 0xFFFE; //put this in hpp maybe

	PC = 0;
	PC = (bus.read(INTERRUPT_VECTOR+1)<<8) | bus.read(INTERRUPT_VECTOR);
}

void CPU::rti()
{
	SP++;
	uint8_t t = bus.read(0x0100 | SP);
	P &= (StatusFlags::BREAK | StatusFlags::UNUSED);
	P |= (~(StatusFlags::BREAK | StatusFlags::UNUSED))&t;

	PC=0;
	SP++;
	PC |= bus.read(0x0100 | SP)<<8;
	SP++;
	PC |= bus.read(0x0100 | SP)<<8;
	
}
