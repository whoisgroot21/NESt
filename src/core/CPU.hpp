#pragma once

#include"CPUBus.hpp"

#include<cstdint>
#include<array>

#include<print>

class CPU
{
public:
	enum StatusFlags : uint8_t
	{
		CARRY = 1 << 0,
		ZERO = 1 << 1,
		IRQ_DISABLE = 1 << 2,
		DECIMAL = 1 << 3,
		BREAK = 1 << 4,
		UNUSED = 1 << 5,
		OVERFLOW = 1 << 6,
		NEGATIVE = 1 << 7
	};

private:
	CPUBus& bus;

	enum class AddressingMode
	{
		IMPLIED,
		ACCUMULATOR,
		IMMEDIATE,
		ABSOLUTE,
		RELATIVE,
		ZERO_PAGE,
		INDIRECT,
		ZERO_PAGE_INDEXED_X,
		ZERO_PAGE_INDEXED_Y,
		ABSOLUTE_INDEXED_X,
		ABSOLUTE_INDEXED_Y,
		INDEXED_INDIRECT,
		INDIRECT_INDEXED
	};

	inline constexpr int get_bytes(AddressingMode am)
	{
		switch(am)
		{
		case AddressingMode::IMPLIED: return 0;
		case AddressingMode::ACCUMULATOR: return 0;
		case AddressingMode::IMMEDIATE: return 1;
		case AddressingMode::ABSOLUTE: return 2;
		case AddressingMode::RELATIVE: return 1;
		case AddressingMode::ZERO_PAGE: return 1;
		case AddressingMode::INDIRECT: return 2;
		case AddressingMode::ZERO_PAGE_INDEXED_X: return 1;
		case AddressingMode::ZERO_PAGE_INDEXED_Y: return 1;
		case AddressingMode::ABSOLUTE_INDEXED_X: return 2;
		case AddressingMode::ABSOLUTE_INDEXED_Y: return 2;
		case AddressingMode::INDEXED_INDIRECT: return 1;
		case AddressingMode::INDIRECT_INDEXED: return 1;
		default: return 0;
		}
	}


	uint8_t fetch_operand();
	void write_memory(uint8_t value);

	//operations
	void nop();

	void clc();
	void sec();
	void cld();
	void sed();
	void cli();
	void sei();
	void clv();

	void inc();
	void dec();
	void inx();
	void dex();
	void iny();
	void dey();
	void adc();
	void sbc();

	void asl();
	void lsr();
	void rol();
	void ror();


	void anda();
	void ora();
	void eor();
	void bit();

	void cmp();
	void cpx();
	void cpy();

	void lda();
	void sta();
	void ldx();
	void stx();
	void ldy();
	void sty();

	void tax();
	void txa();
	void tay();
	void tya();

	void txs();
	void tsx();

	void pha();
	void pla();
	void php();
	void plp();

	void jmp();
	
	void jsr();
	void rts();

	void beq();
	void bne();
	void bpl();
	void bmi();

	void bcc();
	void bcs();
	void bvc();
	void bvs();

	void brk();
	void rti();

	

	//alias for the function pointer
	using Operation = void (CPU::*)();
	struct Instruction
	{
		//std::string_view operation_name;
		//std::string_view opcode;
		Operation operation;
		AddressingMode addressing_mode;
		uint8_t cycles;
		//uint8_t size;
	};

	//ABSOLUTE BEAUTY
	static constexpr Instruction opcode_table[256]={
		/*0x00*/{&CPU::brk, AddressingMode::IMMEDIATE, 7}, /*0x01*/{&CPU::ora, AddressingMode::INDEXED_INDIRECT, 6},
		/*0x02*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x03*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x04*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x05*/{&CPU::ora, AddressingMode::ZERO_PAGE, 3},
		/*0x06*/{&CPU::asl, AddressingMode::ZERO_PAGE, 5}, /*0x07*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x08*/{&CPU::php, AddressingMode::IMPLIED, 3}, /*0x09*/{&CPU::ora, AddressingMode::IMMEDIATE, 2},
		/*0x0A*/{&CPU::asl, AddressingMode::ACCUMULATOR, 2}, /*0x0B*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x0C*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x0D*/{&CPU::ora, AddressingMode::ABSOLUTE, 4},
		/*0x0E*/{&CPU::asl, AddressingMode::ABSOLUTE, 6}, /*0x0F*/{nullptr, AddressingMode::IMPLIED, 0},

		/*0x10*/{&CPU::bpl, AddressingMode::RELATIVE, 2/*or 3 or 4*/}, /*0x11*/{&CPU::ora, AddressingMode::INDIRECT_INDEXED, 5/*6*/},
		/*0x12*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x13*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x14*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x15*/{&CPU::ora, AddressingMode::ZERO_PAGE_INDEXED_X, 4},
		/*0x16*/{&CPU::asl, AddressingMode::ZERO_PAGE_INDEXED_X, 6}, /*0x17*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x18*/{&CPU::clc, AddressingMode::IMPLIED, 2}, /*0x19*/{&CPU::ora, AddressingMode::ABSOLUTE_INDEXED_Y, 4/*5*/},
		/*0x1A*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x1B*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x1C*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x1D*/{&CPU::ora, AddressingMode::ABSOLUTE_INDEXED_X, 4/*5*/},
		/*0x1E*/{&CPU::asl, AddressingMode::ABSOLUTE_INDEXED_X, 7}, /*0x1F*/{nullptr, AddressingMode::IMPLIED, 0},

		/*0x20*/{&CPU::jsr, AddressingMode::ABSOLUTE, 6}, /*0x21*/{&CPU::anda, AddressingMode::INDEXED_INDIRECT, 6},
		/*0x22*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x23*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x24*/{&CPU::bit, AddressingMode::ZERO_PAGE, 3}, /*0x25*/{&CPU::anda, AddressingMode::ZERO_PAGE, 3},
		/*0x26*/{&CPU::rol, AddressingMode::ZERO_PAGE, 5}, /*0x27*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x28*/{&CPU::plp, AddressingMode::IMPLIED, 4}, /*0x29*/{&CPU::anda, AddressingMode::IMMEDIATE, 2},
		/*0x2A*/{&CPU::rol, AddressingMode::ACCUMULATOR, 2}, /*0x2B*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x2C*/{&CPU::bit, AddressingMode::ABSOLUTE, 4}, /*0x2D*/{&CPU::anda, AddressingMode::ABSOLUTE, 4},
		/*0x2E*/{&CPU::rol, AddressingMode::ABSOLUTE, 6}, /*0x2F*/{nullptr, AddressingMode::IMPLIED, 0},

		/*0x30*/{&CPU::bmi, AddressingMode::RELATIVE, 2/*or 3 or 4*/}, /*0x31*/{&CPU::anda, AddressingMode::INDIRECT_INDEXED, 5/*6*/},
		/*0x32*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x33*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x34*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x35*/{&CPU::anda, AddressingMode::ZERO_PAGE_INDEXED_X, 4},
		/*0x36*/{&CPU::rol, AddressingMode::ZERO_PAGE_INDEXED_X, 6}, /*0x37*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x38*/{&CPU::sec, AddressingMode::IMPLIED, 2}, /*0x39*/{&CPU::anda, AddressingMode::ABSOLUTE_INDEXED_Y, 4/*5*/},
		/*0x3A*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x3B*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x3C*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x3D*/{&CPU::anda, AddressingMode::ABSOLUTE_INDEXED_X, 4/*5*/},
		/*0x3E*/{&CPU::rol, AddressingMode::ABSOLUTE_INDEXED_X, 7}, /*0x3F*/{nullptr, AddressingMode::IMPLIED, 0},

		/*0x40*/{&CPU::rti, AddressingMode::IMPLIED, 6}, /*0x41*/{&CPU::eor, AddressingMode::INDEXED_INDIRECT, 6},
		/*0x42*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x43*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x44*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x45*/{&CPU::eor, AddressingMode::ZERO_PAGE, 3},
		/*0x46*/{&CPU::lsr, AddressingMode::ZERO_PAGE, 5}, /*0x47*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x48*/{&CPU::pha, AddressingMode::IMPLIED, 3}, /*0x49*/{&CPU::eor, AddressingMode::IMMEDIATE, 2},
		/*0x4A*/{&CPU::lsr, AddressingMode::ACCUMULATOR, 2}, /*0x4B*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x4C*/{&CPU::jmp, AddressingMode::ABSOLUTE, 3}, /*0x4D*/{&CPU::eor, AddressingMode::ABSOLUTE, 4},
		/*0x4E*/{&CPU::lsr, AddressingMode::ABSOLUTE, 6}, /*0x4F*/{nullptr, AddressingMode::IMPLIED, 0},

		/*0x50*/{&CPU::bvc, AddressingMode::RELATIVE, 2/*or 3 or 4*/}, /*0x51*/{&CPU::eor, AddressingMode::INDIRECT_INDEXED, 5/*6*/},
		/*0x52*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x53*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x54*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x55*/{&CPU::eor, AddressingMode::ZERO_PAGE_INDEXED_X, 4},
		/*0x56*/{&CPU::lsr, AddressingMode::ZERO_PAGE_INDEXED_X, 6}, /*0x57*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x58*/{&CPU::cli, AddressingMode::IMPLIED, 2}, /*0x59*/{&CPU::eor, AddressingMode::ABSOLUTE_INDEXED_Y, 4/*5*/},
		/*0x5A*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x5B*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x5C*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x5D*/{&CPU::eor, AddressingMode::ABSOLUTE_INDEXED_X, 4/*5*/},
		/*0x5E*/{&CPU::lsr, AddressingMode::ABSOLUTE_INDEXED_X, 7}, /*0x5F*/{nullptr, AddressingMode::IMPLIED, 0},

		/*0x60*/{&CPU::rts, AddressingMode::IMPLIED, 6}, /*0x61*/{&CPU::adc, AddressingMode::INDEXED_INDIRECT, 6},
		/*0x62*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x63*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x64*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x65*/{&CPU::adc, AddressingMode::ZERO_PAGE, 3},
		/*0x66*/{&CPU::ror, AddressingMode::ZERO_PAGE, 5}, /*0x67*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x68*/{&CPU::pha, AddressingMode::IMPLIED, 4}, /*0x69*/{&CPU::adc, AddressingMode::IMMEDIATE, 2},
		/*0x6A*/{&CPU::ror, AddressingMode::ACCUMULATOR, 2}, /*0x6B*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x6C*/{&CPU::jmp, AddressingMode::INDIRECT, 5}, /*0x6D*/{&CPU::adc, AddressingMode::ABSOLUTE, 4},
		/*0x6E*/{&CPU::ror, AddressingMode::ABSOLUTE, 6}, /*0x6F*/{nullptr, AddressingMode::IMPLIED, 0},

		/*0x70*/{&CPU::bvs, AddressingMode::RELATIVE, 2/*or 3 or 4*/}, /*0x71*/{&CPU::adc, AddressingMode::INDIRECT_INDEXED, 5/*6*/},
		/*0x72*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x73*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x74*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x75*/{&CPU::adc, AddressingMode::ZERO_PAGE_INDEXED_X, 4},
		/*0x76*/{&CPU::ror, AddressingMode::ZERO_PAGE_INDEXED_X, 6}, /*0x77*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x78*/{&CPU::sei, AddressingMode::IMPLIED, 2}, /*0x79*/{&CPU::adc, AddressingMode::ABSOLUTE_INDEXED_X, 4/*5*/},
		/*0x7A*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x7B*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x7C*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x7D*/{&CPU::adc, AddressingMode::ABSOLUTE_INDEXED_X, 4/*5*/},
		/*0x7E*/{&CPU::ror, AddressingMode::ABSOLUTE_INDEXED_X, 7}, /*0x7F*/{nullptr, AddressingMode::IMPLIED, 0},

		/*0x80*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x81*/{&CPU::sta, AddressingMode::INDEXED_INDIRECT, 6},
		/*0x82*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x83*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x84*/{&CPU::sty, AddressingMode::ZERO_PAGE, 3}, /*0x85*/{&CPU::sta, AddressingMode::ZERO_PAGE, 3},
		/*0x86*/{&CPU::stx, AddressingMode::ZERO_PAGE, 3}, /*0x87*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x88*/{&CPU::dey, AddressingMode::IMPLIED, 2}, /*0x89*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x8A*/{&CPU::txa, AddressingMode::IMPLIED, 2}, /*0x8B*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x8C*/{&CPU::sty, AddressingMode::ABSOLUTE, 4}, /*0x8D*/{&CPU::sta, AddressingMode::ABSOLUTE, 4},
		/*0x8E*/{&CPU::stx, AddressingMode::ABSOLUTE, 4}, /*0x8F*/{nullptr, AddressingMode::IMPLIED, 0},

		/*0x90*/{&CPU::bcc, AddressingMode::RELATIVE, 2/*or 3 or 4*/}, /*0x91*/{&CPU::sta, AddressingMode::INDIRECT_INDEXED, 5/*6*/},
		/*0x92*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x93*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x94*/{&CPU::sty, AddressingMode::ZERO_PAGE_INDEXED_X, 4}, /*0x95*/{&CPU::sta, AddressingMode::ZERO_PAGE_INDEXED_X, 4},
		/*0x96*/{&CPU::stx, AddressingMode::ZERO_PAGE_INDEXED_Y, 4}, /*0x97*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x98*/{&CPU::tya, AddressingMode::IMPLIED, 2}, /*0x99*/{&CPU::sta, AddressingMode::ABSOLUTE_INDEXED_Y, 5},
		/*0x9A*/{&CPU::txs, AddressingMode::IMPLIED, 2}, /*0x9B*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0x9C*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x9D*/{&CPU::sta, AddressingMode::ABSOLUTE_INDEXED_X, 5},
		/*0x9E*/{nullptr, AddressingMode::IMPLIED, 0}, /*0x9F*/{nullptr, AddressingMode::IMPLIED, 0},

		/*0xA0*/{&CPU::ldy, AddressingMode::IMMEDIATE, 2}, /*0xA1*/{&CPU::lda, AddressingMode::INDEXED_INDIRECT, 6},
		/*0xA2*/{&CPU::ldx, AddressingMode::IMMEDIATE, 2}, /*0xA3*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0xA4*/{&CPU::ldy, AddressingMode::ZERO_PAGE, 3}, /*0xA5*/{&CPU::lda, AddressingMode::ZERO_PAGE, 3},
		/*0xA6*/{&CPU::ldx, AddressingMode::ZERO_PAGE, 3}, /*0xA7*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0xA8*/{&CPU::tay, AddressingMode::IMPLIED, 2}, /*0xA9*/{&CPU::lda, AddressingMode::IMMEDIATE, 2},
		/*0xAA*/{&CPU::tax, AddressingMode::IMPLIED, 2}, /*0xAB*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0xAC*/{&CPU::ldy, AddressingMode::ABSOLUTE, 4}, /*0xAD*/{&CPU::lda, AddressingMode::ABSOLUTE, 4},
		/*0xAE*/{&CPU::ldx, AddressingMode::ABSOLUTE, 4}, /*0xAF*/{nullptr, AddressingMode::IMPLIED, 0},

		/*0xB0*/{&CPU::bcs, AddressingMode::RELATIVE, 2/*or 3 or 4*/}, /*0xB1*/{&CPU::lda, AddressingMode::INDIRECT_INDEXED, 5/*6*/},
		/*0xB2*/{nullptr, AddressingMode::IMPLIED, 0}, /*0xB3*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0xB4*/{&CPU::ldy, AddressingMode::ZERO_PAGE_INDEXED_X, 4}, /*0xB5*/{&CPU::lda, AddressingMode::ZERO_PAGE_INDEXED_X, 4},
		/*0xB6*/{&CPU::ldx, AddressingMode::ZERO_PAGE_INDEXED_Y, 4}, /*0xB7*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0xB8*/{&CPU::clv, AddressingMode::IMPLIED, 2}, /*0xB9*/{&CPU::lda, AddressingMode::ABSOLUTE_INDEXED_Y, 4/*5*/},
		/*0xBA*/{&CPU::tsx, AddressingMode::IMPLIED, 2}, /*0xBB*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0xBC*/{&CPU::ldy, AddressingMode::ABSOLUTE_INDEXED_X, 4/*5*/}, /*0xBD*/{&CPU::lda, AddressingMode::ABSOLUTE_INDEXED_X, 4/*5*/},
		/*0xBE*/{&CPU::ldx, AddressingMode::ABSOLUTE_INDEXED_Y, 4/*5*/}, /*0xBF*/{nullptr, AddressingMode::IMPLIED, 0},

		/*0xC0*/{&CPU::cpy, AddressingMode::IMPLIED, 2}, /*0xC1*/{&CPU::cmp, AddressingMode::INDEXED_INDIRECT, 6},
		/*0xC2*/{nullptr, AddressingMode::IMPLIED, 0}, /*0xC3*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0xC4*/{&CPU::cpy, AddressingMode::ZERO_PAGE, 3}, /*0xC5*/{&CPU::cmp, AddressingMode::ZERO_PAGE, 3},
		/*0xC6*/{&CPU::dec, AddressingMode::ZERO_PAGE, 5}, /*0xC7*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0xC8*/{&CPU::iny, AddressingMode::IMPLIED, 2}, /*0xC9*/{&CPU::cmp, AddressingMode::IMMEDIATE, 2},
		/*0xCA*/{&CPU::dex, AddressingMode::IMPLIED, 2}, /*0xCB*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0xCC*/{&CPU::cpy, AddressingMode::ABSOLUTE, 4}, /*0xCD*/{&CPU::cmp, AddressingMode::ABSOLUTE, 4},
		/*0xCE*/{&CPU::dec, AddressingMode::ABSOLUTE, 6}, /*0xCF*/{nullptr, AddressingMode::IMPLIED, 0},

		/*0xD2*/{&CPU::bne, AddressingMode::RELATIVE, 2/*or 3 or 4*/}, /*0xD3*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0xD0*/{nullptr, AddressingMode::IMPLIED, 0}, /*0xD1*/{&CPU::cmp, AddressingMode::INDIRECT_INDEXED, 5/*6*/},
		/*0xD4*/{nullptr, AddressingMode::IMPLIED, 0}, /*0xD5*/{&CPU::cmp, AddressingMode::ZERO_PAGE_INDEXED_X, 4},
		/*0xD6*/{&CPU::dec, AddressingMode::ZERO_PAGE_INDEXED_X, 6}, /*0xD7*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0xD8*/{&CPU::cld, AddressingMode::IMPLIED, 2}, /*0xD9*/{&CPU::cmp, AddressingMode::ABSOLUTE_INDEXED_Y, 4/*5*/},
		/*0xDA*/{nullptr, AddressingMode::IMPLIED, 0}, /*0xDB*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0xDC*/{nullptr, AddressingMode::IMPLIED, 0}, /*0xDD*/{&CPU::cmp, AddressingMode::ABSOLUTE_INDEXED_X, 4/*5*/},
		/*0xDE*/{&CPU::dec, AddressingMode::ABSOLUTE_INDEXED_X, 7}, /*0xDF*/{nullptr, AddressingMode::IMPLIED, 0},

		/*0xE0*/{&CPU::cpx, AddressingMode::IMMEDIATE, 2}, /*0xE1*/{&CPU::sbc, AddressingMode::INDEXED_INDIRECT, 6},
		/*0xE2*/{nullptr, AddressingMode::IMPLIED, 0}, /*0xE3*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0xE4*/{&CPU::cpx, AddressingMode::ZERO_PAGE, 3}, /*0xE5*/{&CPU::sbc, AddressingMode::ZERO_PAGE, 3},
		/*0xE6*/{&CPU::inc, AddressingMode::ZERO_PAGE, 5}, /*0xE7*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0xE8*/{&CPU::inx, AddressingMode::IMPLIED, 2}, /*0xE9*/{&CPU::sbc, AddressingMode::IMMEDIATE, 2},
		/*0xEA*/{&CPU::nop, AddressingMode::IMPLIED, 2}, /*0xEB*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0xEC*/{&CPU::cpx, AddressingMode::ABSOLUTE, 4}, /*0xED*/{&CPU::sbc, AddressingMode::ABSOLUTE, 4},
		/*0xEE*/{&CPU::inc, AddressingMode::ABSOLUTE, 6}, /*0xEF*/{nullptr, AddressingMode::IMPLIED, 0},

		/*0xF0*/{&CPU::beq, AddressingMode::RELATIVE, 2/*or 3 or 4*/}, /*0xF1*/{&CPU::sbc, AddressingMode::INDIRECT_INDEXED, 5/*6*/},
		/*0xF2*/{nullptr, AddressingMode::IMPLIED, 0}, /*0xF3*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0xF4*/{nullptr, AddressingMode::IMPLIED, 0}, /*0xF5*/{&CPU::sbc, AddressingMode::ZERO_PAGE_INDEXED_X, 4},
		/*0xF6*/{&CPU::inc, AddressingMode::ZERO_PAGE_INDEXED_X, 6}, /*0xF7*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0xF8*/{&CPU::sed, AddressingMode::IMPLIED, 2}, /*0xF9*/{&CPU::sbc, AddressingMode::ABSOLUTE_INDEXED_X, 4/*5*/},
		/*0xFA*/{nullptr, AddressingMode::IMPLIED, 0}, /*0xFB*/{nullptr, AddressingMode::IMPLIED, 0},
		/*0xFC*/{nullptr, AddressingMode::IMPLIED, 0}, /*0xFD*/{&CPU::sbc, AddressingMode::ABSOLUTE_INDEXED_X, 4/*5*/},
		/*0xFE*/{&CPU::inc, AddressingMode::ABSOLUTE_INDEXED_X, 7}, /*0xFF*/{nullptr, AddressingMode::IMPLIED, 0},

	};


	Instruction current_instr;

	uint16_t PC;

	uint8_t A, X, Y;

	uint8_t SP;

	uint8_t P;


public:
	CPU(CPUBus& bus);

	void start();
	void reset();
	
	void step();


	/*
	struct CPUState
	{
		uint16_t PC;
		uint8_t A, X, Y;
		uint8_t SP;
		uint8_t P;

		//uint8_t opcode;
		//std::string_view operation;
		//AddressingMode addressing_mode;
		//uint8_t cycles;
	};
	
	//CPUState get_state();
	*/
	
	//trash remove later
	inline void print_state()
	{
		std::print("Cycles left: {}\nPC: {}\nA: {}\nX: {}\nY: {}\nSP: {}\nP: {}\n", (int)current_instr.cycles, (int)PC, (int)A, (int)X, (int)Y, (int)SP, (int)P);
	}

};