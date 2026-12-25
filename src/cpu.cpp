// cpu.cpp

#include "cpu.h"
#include "mem.h"
#include "EMCU.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

static size_t _print_row;
static size_t _print_col;

static ecpu_reg_file_t _ecpu_regs;
static ecpu_instr_t* _instruction;


#define PC		   _ecpu_regs.pc
#define SP         _ecpu_regs.sp
#define FP         _ecpu_regs.fp
#define REGERR	   _ecpu_regs.error
#define RETADR	   _ecpu_regs.ra
#define OPCODE     _instruction->opcode
#define OP1        _instruction->op1
#define OP2        _instruction->op2
#define OP3        _instruction->op3
#define REG(t,n)   (_ecpu_regs.registers[t][n])
#define L(n)	   (_ecpu_regs.registers[0][(n)])
#define G(n)	   (_ecpu_regs.registers[1][(n)])
#define GLB_SIZE   (sizeof(_ecpu_regs.registers[1]) / sizeof(_ecpu_regs.registers[1][0]))
#define LOC_SIZE   (sizeof(_ecpu_regs.registers[0]) / sizeof(_ecpu_regs.registers[0][0]))

static const char* cpu_opcode_name[OPCODE_SIZE]
{
    "ERR",
    "NOP",
    "SUM",
    "SUB",
    "MUL",
    "DIV",
    "MOV",
    "JMP",
    "JLT",
    "JEQ",
    "JNE",
    "JGT",
    "JAL",
    "NOR",
    "ORR",
    "AND",
    "NOT",
    "XOR",
    "NND",
    "LIM",
    "SBY",
    "LBY",
    "SWD",
    "LWD",
    "SLN",
    "LLN",
    "SYS",
    "INT",
    "RET",
    "TST",
    "RST",
    "PSH",
    "POP",
    "JRG",
    "SHL",
    "SHR"
};

void cpu_init()
{
	PC	   = 0x00;
    SP     = 0x00;
    FP     = 0x00;
    RETADR = 0x00;
	REGERR = 0x00;

	for (uint32_t i = 0; i < GLB_SIZE; i++)
	{
        G(i) = 0;
	}

	for (uint32_t i = 0; i < LOC_SIZE; i++)
	{
		L(i) = 0;
	}

	_instruction = NULL;

    _print_row = 0;
    _print_col = 0;
}

void fetch()
{
    if ((REGERR & ecpu_errcode_t::ERR_ILLG_INSTR) ||
        (REGERR & ecpu_errcode_t::ERR_ZERO_INSTR) ||
        (REGERR & ecpu_errcode_t::ERR_UNVALID_PTR) ||
        (REGERR & ecpu_errcode_t::ERR_PC_OOB) ||
        (REGERR & ecpu_errcode_t::ERR_RF_OOB))
    {
        // Se sono asseriti questi errori sono in FAULT
        return;
    }

	_instruction = reinterpret_cast<ecpu_instr_t*>(mem(PC, emem_access_type_t::EMEM_READ));
    if (_instruction == NULL)
    {
        REGERR = REGERR | ERR_PC_OOB;
    }
}

void decode()
{
    if ((REGERR & ecpu_errcode_t::ERR_ILLG_INSTR) ||
        (REGERR & ecpu_errcode_t::ERR_ZERO_INSTR) ||
        (REGERR & ecpu_errcode_t::ERR_UNVALID_PTR) ||
        (REGERR & ecpu_errcode_t::ERR_PC_OOB) ||
        (REGERR & ecpu_errcode_t::ERR_RF_OOB))
    {
        // Se sono asseriti questi errori sono in FAULT
        return;
    }

    switch (OPCODE)
    {
	case _ERR: REGERR = REGERR | ERR_ZERO_INSTR; break;
    case _NOP: break;
    case _SUM: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = REGERR | ERR_RF_OOB; break;
    case _SUB: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = REGERR | ERR_RF_OOB; break;
    case _MUL: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = REGERR | ERR_RF_OOB; break;
    case _DIV: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = REGERR | ERR_RF_OOB; break;
    case _MOV: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00) REGERR = REGERR | ERR_RF_OOB; break;
    case _JMP: break;
    case _JLT: if (OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = REGERR | ERR_RF_OOB; break;
    case _JEQ: if (OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = REGERR | ERR_RF_OOB; break;
    case _JNE: if (OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = REGERR | ERR_RF_OOB; break;
    case _JGT: if (OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = REGERR | ERR_RF_OOB; break;
    case _JAL: break;
    case _NOR: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = REGERR | ERR_RF_OOB; break;
    case _ORR: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = REGERR | ERR_RF_OOB; break;
    case _AND: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = REGERR | ERR_RF_OOB; break;
    case _NOT: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00) REGERR = REGERR | ERR_RF_OOB; break;
    case _XOR: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = REGERR | ERR_RF_OOB; break;
    case _NND: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = REGERR | ERR_RF_OOB; break;
    case _LIM: if (OP1.Reg.ZERO != 0x00) REGERR = REGERR | ERR_RF_OOB; break;
    case _SBY: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00) REGERR = REGERR | ERR_RF_OOB; break;
    case _LBY: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00) REGERR = REGERR | ERR_RF_OOB; break;
    case _SWD: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00) REGERR = REGERR | ERR_RF_OOB; break;
    case _LWD: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00) REGERR = REGERR | ERR_RF_OOB; break;
    case _SLN: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00) REGERR = REGERR | ERR_RF_OOB; break;
    case _LLN: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00) REGERR = REGERR | ERR_RF_OOB; break;
    case _SYS: break;
    case _INT: break;
    case _RET: break;
    case _TST: break;
    case _RST: break;
    case _PSH: if (OP1.Reg.ZERO != 0x00) REGERR = REGERR | ERR_RF_OOB; break;
    case _POP: if (OP1.Reg.ZERO != 0x00) REGERR = REGERR | ERR_RF_OOB; if (SP < sizeof(uint32_t)) REGERR = REGERR | ERR_UNVALID_PTR; break;
    case _JRG: if (OP1.Reg.ZERO != 0x00) REGERR = REGERR | ERR_RF_OOB; break;
    case _SHL: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = REGERR | ERR_RF_OOB; break;
    case _SHR: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = REGERR | ERR_RF_OOB; break;
	default: REGERR = ERR_ILLG_INSTR; break;
    }
}

void execute()
{
    if ((REGERR & ecpu_errcode_t::ERR_ILLG_INSTR) ||
        (REGERR & ecpu_errcode_t::ERR_ZERO_INSTR) ||
        (REGERR & ecpu_errcode_t::ERR_UNVALID_PTR) ||
        (REGERR & ecpu_errcode_t::ERR_PC_OOB) ||
        (REGERR & ecpu_errcode_t::ERR_RF_OOB))
    {
        // Se sono asseriti questi errori sono in FAULT
        return;
    }

    switch (OPCODE)
    {
    case _ERR: return;
    case _NOP: PC = PC + sizeof(ecpu_instr_t); break;
    case _SUM:
    {
        int64_t a = static_cast<int32_t>(REG(OP2.Reg.reg_type, OP2.Reg.reg_number));
        int64_t b = static_cast<int32_t>(REG(OP3.Reg.reg_type, OP3.Reg.reg_number));
        int64_t result = a + b;

        if (result > INT32_MAX)
            REGERR = ERR_OVERFLOW;
        else if (result < INT32_MIN)
            REGERR = ERR_UNDERFLOW;

        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) = static_cast<uint32_t>(result);

        PC = PC + sizeof(ecpu_instr_t);
        break;
    }
    case _SUB:
    {
        int64_t a = static_cast<int32_t>(REG(OP2.Reg.reg_type, OP2.Reg.reg_number));
        int64_t b = static_cast<int32_t>(REG(OP3.Reg.reg_type, OP3.Reg.reg_number));
        int64_t result = a - b;

        if (result > INT32_MAX)
            REGERR = ERR_OVERFLOW;
        else if (result < INT32_MIN)
            REGERR = ERR_UNDERFLOW;

        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) = static_cast<uint32_t>(result);

        PC = PC + sizeof(ecpu_instr_t);
        break;
    }
    case _MUL:
    {
        int64_t a = static_cast<int32_t>(REG(OP2.Reg.reg_type, OP2.Reg.reg_number));
        int64_t b = static_cast<int32_t>(REG(OP3.Reg.reg_type, OP3.Reg.reg_number));
        int64_t result = a * b;

        if (result > INT32_MAX)
            REGERR = ERR_OVERFLOW;
        else if (result < INT32_MIN)
            REGERR = ERR_UNDERFLOW;

        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) = static_cast<uint32_t>(result);

        PC = PC + sizeof(ecpu_instr_t);
        break;
    }
    case _DIV:
    {
        int64_t a = static_cast<int32_t>(REG(OP2.Reg.reg_type, OP2.Reg.reg_number));
        int64_t b = static_cast<int32_t>(REG(OP3.Reg.reg_type, OP3.Reg.reg_number));

        if (b == 0)
        {
            REGERR = ERR_ZERO_DIV;
        }
        else
        {
            int64_t result = a / b;

            if (result > INT32_MAX)
                REGERR = ERR_OVERFLOW;
            else if (result < INT32_MIN)
                REGERR = ERR_UNDERFLOW;

            REG(OP1.Reg.reg_type, OP1.Reg.reg_number) = static_cast<uint32_t>(result);
        }

        PC = PC + sizeof(ecpu_instr_t);
        break;
    }
    case _MOV:
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) = REG(OP2.Reg.reg_type, OP2.Reg.reg_number);
        PC = PC + sizeof(ecpu_instr_t);
        break;
    case _JMP: PC = OP1.Val; break;
    case _JLT: PC = (REG(OP2.Reg.reg_type, OP2.Reg.reg_number) <  REG(OP3.Reg.reg_type, OP3.Reg.reg_number)) ? OP1.Val : PC + sizeof(ecpu_instr_t);  break;
    case _JEQ: PC = (REG(OP2.Reg.reg_type, OP2.Reg.reg_number) == REG(OP3.Reg.reg_type, OP3.Reg.reg_number)) ? OP1.Val : PC + sizeof(ecpu_instr_t);  break;
    case _JNE: PC = (REG(OP2.Reg.reg_type, OP2.Reg.reg_number) != REG(OP3.Reg.reg_type, OP3.Reg.reg_number)) ? OP1.Val : PC + sizeof(ecpu_instr_t);  break;
    case _JGT: PC = (REG(OP2.Reg.reg_type, OP2.Reg.reg_number) >  REG(OP3.Reg.reg_type, OP3.Reg.reg_number)) ? OP1.Val : PC + sizeof(ecpu_instr_t);  break;
    case _JAL:
    {   
        RETADR = PC + sizeof(ecpu_instr_t);
        PC = OP1.Val;
        break;
    }
    case _NOR:
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) =
        ~(REG(OP2.Reg.reg_type, OP2.Reg.reg_number) | REG(OP3.Reg.reg_type, OP3.Reg.reg_number));
        PC = PC + sizeof(ecpu_instr_t);
        break;
    case _ORR:
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) =
        (REG(OP2.Reg.reg_type, OP2.Reg.reg_number) | REG(OP3.Reg.reg_type, OP3.Reg.reg_number));
        PC = PC + sizeof(ecpu_instr_t);
        break;
    case _AND:
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) =
        (REG(OP2.Reg.reg_type, OP2.Reg.reg_number) & REG(OP3.Reg.reg_type, OP3.Reg.reg_number));
        PC = PC + sizeof(ecpu_instr_t);
        break;
    case _NOT:
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) = ~(REG(OP2.Reg.reg_type, OP2.Reg.reg_number));
        PC = PC + sizeof(ecpu_instr_t);
        break;
    case _XOR:
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) =
        (REG(OP2.Reg.reg_type, OP2.Reg.reg_number) ^ REG(OP3.Reg.reg_type, OP3.Reg.reg_number));
        PC = PC + sizeof(ecpu_instr_t);
        break;
    case _NND:
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) =
        ~(REG(OP2.Reg.reg_type, OP2.Reg.reg_number) & REG(OP3.Reg.reg_type, OP3.Reg.reg_number));
        PC = PC + sizeof(ecpu_instr_t);
        break;
    case _LIM:
        if (OP1.Reg.reg_fp == 0) REG(OP1.Reg.reg_type, OP1.Reg.reg_number) = OP2.Val;
        else FP = OP2.Val;
        PC = PC + sizeof(ecpu_instr_t);
        break;
    case _SBY:
    {
        uint64_t mem_address = REG(OP1.Reg.reg_type, OP1.Reg.reg_number);
        uint8_t byte_to_write = REG(OP2.Reg.reg_type, OP2.Reg.reg_number) & 0xFF;
        uint8_t* dest = reinterpret_cast<uint8_t*>(mem(mem_address, emem_access_type_t::EMEM_WRITE));
        if (dest == NULL)
        {
            REGERR = REGERR | ERR_UNVALID_PTR;
            break;
        }
        *dest = byte_to_write;
        PC = PC + sizeof(ecpu_instr_t);
        break;
    }
    case _LBY:
    {
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number);
        uint64_t mem_address = REG(OP2.Reg.reg_type, OP2.Reg.reg_number);
        uint8_t* dest = reinterpret_cast<uint8_t*>(mem(mem_address, emem_access_type_t::EMEM_READ));
        if (dest == NULL)
        {
            REGERR = REGERR | ERR_UNVALID_PTR;
            break;
        }
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) = *dest;

        PC = PC + sizeof(ecpu_instr_t);
        break;
    }
    case _SWD:
    {
        uint64_t mem_address = REG(OP1.Reg.reg_type, OP1.Reg.reg_number);
        uint16_t word_to_write = REG(OP2.Reg.reg_type, OP2.Reg.reg_number) & 0xFFFF;
        uint16_t* dest = reinterpret_cast<uint16_t*>(mem(mem_address, emem_access_type_t::EMEM_WRITE));
        if (dest == NULL)
        {
            REGERR = REGERR | ERR_UNVALID_PTR;
            break;
        }
        *dest = word_to_write;

        if (mem_address == TONE_BASE)
        {
            EMCU_Play(word_to_write);
        }

        PC = PC + sizeof(ecpu_instr_t);
        break;
    }
    case _LWD:
    {
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number);
        uint64_t mem_address = REG(OP2.Reg.reg_type, OP2.Reg.reg_number);
        uint16_t* dest = reinterpret_cast<uint16_t*>(mem(mem_address, emem_access_type_t::EMEM_READ));
        if (dest == NULL)
        {
            REGERR = REGERR | ERR_UNVALID_PTR;
            break;
        }
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) = *dest;
        PC = PC + sizeof(ecpu_instr_t);
        break;
    }
    case _SLN:
    {
        uint64_t mem_address = REG(OP1.Reg.reg_type, OP1.Reg.reg_number);
        uint32_t long_to_write = REG(OP2.Reg.reg_type, OP2.Reg.reg_number) & 0xFFFFFFFF;
        uint32_t* dest = reinterpret_cast<uint32_t*>(mem(mem_address, emem_access_type_t::EMEM_WRITE));
        if (dest == NULL)
        {
            REGERR = REGERR | ERR_UNVALID_PTR;
            break;
        }
        *dest = long_to_write;
        PC = PC + sizeof(ecpu_instr_t);
        break;
    }
    case _LLN:
    {
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number);
        uint32_t mem_address = REG(OP2.Reg.reg_type, OP2.Reg.reg_number);
        uint32_t* dest = reinterpret_cast<uint32_t*>(mem(mem_address, emem_access_type_t::EMEM_READ));
        if (dest == NULL)
        {
            REGERR = REGERR | ERR_UNVALID_PTR;
            break;
        }
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) = *dest;
        PC = PC + sizeof(ecpu_instr_t);
        break;
    }
    case _SYS:
        // Reserved opcode, treat as NOP
        PC = PC + sizeof(ecpu_instr_t);
        break;
    case _INT:
    {
        uint32_t* dest = reinterpret_cast<uint32_t*>(mem(emem_reserved_addr_t::MEM_ADDR_IVT_BASE + 4 * (OP1.Val & 0xff), emem_access_type_t::EMEM_READ));
        if (dest == NULL)
        {
            REGERR = REGERR | ERR_UNVALID_PTR;
            break;
        }
        RETADR = PC + sizeof(ecpu_instr_t);
        PC = *(dest);
        break;
    }
    case _RET: PC = RETADR; break;
    case _TST: PC = PC + sizeof(ecpu_instr_t); break; /* TODO : Test error */
    case _RST: PC = 0; break;
    case _PSH:
    {
        uint32_t* dest = reinterpret_cast<uint32_t*>(mem(FP + SP, emem_access_type_t::EMEM_WRITE));
        if (dest == NULL)
        {
            REGERR = REGERR | ERR_UNVALID_PTR;
            break;
        }

        if (OP1.Reg.reg_ra == 0) *dest = REG(OP1.Reg.reg_type, OP1.Reg.reg_number);
        else *dest = RETADR;

        SP += sizeof(uint32_t);
        PC = PC + sizeof(ecpu_instr_t);
        break;
    }
    case _POP:
    {
        uint32_t* dest = reinterpret_cast<uint32_t*>(mem(FP + SP - sizeof(uint32_t), emem_access_type_t::EMEM_READ));
        if (dest == NULL)
        {
            REGERR = REGERR | ERR_UNVALID_PTR;
            break;
        }

        SP -= sizeof(uint32_t);
        if (OP1.Reg.reg_ra == 0) REG(OP1.Reg.reg_type, OP1.Reg.reg_number) = *dest;
        else RETADR = *dest;

        PC = PC + sizeof(ecpu_instr_t);
        break;
    }
    case _JRG: PC = REG(OP1.Reg.reg_type, OP1.Reg.reg_number); break;
    case _SHL: REG(OP1.Reg.reg_type, OP1.Reg.reg_number) = REG(OP2.Reg.reg_type, OP2.Reg.reg_number) << REG(OP3.Reg.reg_type, OP3.Reg.reg_number); PC = PC + sizeof(ecpu_instr_t); break;
    case _SHR: REG(OP1.Reg.reg_type, OP1.Reg.reg_number) = REG(OP2.Reg.reg_type, OP2.Reg.reg_number) >> REG(OP3.Reg.reg_type, OP3.Reg.reg_number); PC = PC + sizeof(ecpu_instr_t); break;
    default: PC = PC + sizeof(ecpu_instr_t); break;
    }
}

void cpu_set_ext_program_counter(uint32_t pc_val)
{
    PC = pc_val;
}

void cpu_read_reg_file(ecpu_reg_file_t* reg)
{
    reg->error  = REGERR;
    reg->ra     = RETADR;
    reg->pc     = PC;
    reg->sp     = SP;
    reg->fp     = FP;

    for (uint8_t i = 0; i < 32; i++)
    {
        reg->registers[0][i] = REG(0, i);
        reg->registers[1][i] = REG(1, i);
    }
}

const char* cpu_opcode_to_name(ecpu_opcode_t opcode)
{
    int idx = static_cast<int>(opcode);

    if (idx < OPCODE_SIZE)
        return cpu_opcode_name[idx];
    else
        return "ILL";
}
