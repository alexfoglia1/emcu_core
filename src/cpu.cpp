// cpu.cpp

#include "cpu.h"
#include "mem.h"
#include "EasyMCU.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

static size_t _print_row;
static size_t _print_col;

/** Todo syscall.cpp **/
uint32_t syscall_print(void* args)
{
    /** Print syscall : assuming args is pointer to 1 char* **/
    char* string = reinterpret_cast<char*>(args);
  
    EasyMCU_printf(string, mem(VMEM_BASE), _print_col, _print_row);
    return 0;
}

uint32_t syscall_vsync(void* args)
{
    /** Generate signal video sync **/
    uint8_t flags = *reinterpret_cast<uint8_t*>(mem(VMEM_FLAGS_BASE));
    flags |= VMEM_FLAG_VSYNC;
    *reinterpret_cast<uint8_t*>(mem(VMEM_FLAGS_BASE)) = flags;
    return 0;
}

uint32_t syscall_keypress(void* args)
{
    /** Keypress syscall : assuming args is keystroke **/
    int key = *reinterpret_cast<int*>(args);

    return EasyMCU_IsKeyPressed(key) ? 1 : 0;
}

uint32_t syscall_ticks(void* args)
{
    return EasyMCU_GetTicks();
}

uint32_t syscall_sleep(void* args)
{
    /** Keypress syscall : assuming args is milliseconds **/
    uint32_t millis = *reinterpret_cast<uint32_t*>(args);

    return EasyMCU_Sleep(millis);
}

static ecpu_reg_file_t _ecpu_regs;
static ecpu_instr_t* _instruction;
static const ecpu_syscall_func_t syscall[SYSCALL_SIZE] =
{
    syscall_print,
    syscall_vsync,
    syscall_keypress,
    syscall_ticks,
    syscall_sleep
};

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
};

static void load_firmware()
{
    FILE* f = fopen("firmware.eelf", "rb");

    emem_elf_hdr_t elf_desc{};
    fread(&elf_desc, 1, 16, f);
    elf_desc.data = new uint8_t[elf_desc.data_size];
    fread(elf_desc.data, elf_desc.data_size, 1, f);
    elf_desc.text = NULL;
    
    fclose(f);

    mem_init();
    emem_prog_err_t err = mem_program(&elf_desc);
    printf("firmware.eelf program result(%d)\n", err);

    /** Per ora glielo passo perchè la logica di print è ancora in EasyMCU.dll, poi dovrà essere nel firmware **/
    EasyMCU_init(mem(elf_desc.data_base));
    delete[] elf_desc.data;
}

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

    load_firmware();
}

void fetch()
{
	_instruction = reinterpret_cast<ecpu_instr_t*>(mem(PC));
}

void decode()
{

    switch (OPCODE)
    {
	case ERR: REGERR = ERR_ZERO_INSTR; break;
    case NOP: break;
    case SUM: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = ERR_RF_OOB; break;
    case SUB: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = ERR_RF_OOB; break;
    case MUL: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = ERR_RF_OOB; break;
    case DIV: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = ERR_RF_OOB; break;
    case MOV: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00) REGERR = ERR_RF_OOB; break;
    case JMP: break;
    case JLT: if (OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = ERR_RF_OOB; break;
    case JEQ: if (OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = ERR_RF_OOB; break;
    case JNE: if (OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = ERR_RF_OOB; break;
    case JGT: if (OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = ERR_RF_OOB; break;
    case JAL: break;
    case NOR: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = ERR_RF_OOB; break;
    case ORR: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = ERR_RF_OOB; break;
    case AND: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = ERR_RF_OOB; break;
    case NOT: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00) REGERR = ERR_RF_OOB; break;
    case XOR: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = ERR_RF_OOB; break;
    case NND: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00 || OP3.Reg.ZERO != 0) REGERR = ERR_RF_OOB; break;
    case LIM: if (OP1.Reg.ZERO != 0x00) REGERR = ERR_RF_OOB; break;
    case SBY: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00) REGERR = ERR_RF_OOB; break;
    case LBY: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00) REGERR = ERR_RF_OOB; break;
    case SWD: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00) REGERR = ERR_RF_OOB; break;
    case LWD: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00) REGERR = ERR_RF_OOB; break;
    case SLN: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00) REGERR = ERR_RF_OOB; break;
    case LLN: if (OP1.Reg.ZERO != 0x00 || OP2.Reg.ZERO != 0x00) REGERR = ERR_RF_OOB; break;
    case SYS: break; /* TODO : Malformed instruction if syscall not recognized */
    case INT: break; /* TODO : Malformed instruction if SW interrupt not recognized */
    case RET: break;
    case TST: break;
    case RST: break;
    case PSH: if (OP1.Reg.ZERO != 0x00) REGERR = ERR_RF_OOB; break;
    case POP: if (OP1.Reg.ZERO != 0x00) REGERR = ERR_RF_OOB; if (SP < sizeof(uint32_t)) REGERR = ERR_UNVALID_PTR; break;
	default: REGERR = ERR_ILLG_INSTR; break;
    }
}

void execute()
{
    switch (OPCODE)
    {
    case ERR: return;
    case NOP: PC = PC + sizeof(ecpu_instr_t); break;
    case SUM:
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
    case SUB:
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
    case MUL:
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
    case DIV:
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
    case MOV: 
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) = REG(OP2.Reg.reg_type, OP2.Reg.reg_number);
        PC = PC + sizeof(ecpu_instr_t);
        break;
    case JMP: PC = OP1.Val; break;
    case JLT: PC = (REG(OP2.Reg.reg_type, OP2.Reg.reg_number) <  REG(OP3.Reg.reg_type, OP3.Reg.reg_number)) ? OP1.Val : PC + sizeof(ecpu_instr_t);  break;
    case JEQ: PC = (REG(OP2.Reg.reg_type, OP2.Reg.reg_number) == REG(OP3.Reg.reg_type, OP3.Reg.reg_number)) ? OP1.Val : PC + sizeof(ecpu_instr_t);  break;
    case JNE: PC = (REG(OP2.Reg.reg_type, OP2.Reg.reg_number) != REG(OP3.Reg.reg_type, OP3.Reg.reg_number)) ? OP1.Val : PC + sizeof(ecpu_instr_t);  break;
    case JGT: PC = (REG(OP2.Reg.reg_type, OP2.Reg.reg_number) >  REG(OP3.Reg.reg_type, OP3.Reg.reg_number)) ? OP1.Val : PC + sizeof(ecpu_instr_t);  break;
    case JAL:
    {   
        RETADR = PC + sizeof(ecpu_instr_t);
        PC = OP1.Val;
        break;
    }
    case NOR:
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) =
        ~(REG(OP2.Reg.reg_type, OP2.Reg.reg_number) | REG(OP3.Reg.reg_type, OP3.Reg.reg_number));
        PC = PC + sizeof(ecpu_instr_t);
        break;
    case ORR:
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) =
        (REG(OP2.Reg.reg_type, OP2.Reg.reg_number) | REG(OP3.Reg.reg_type, OP3.Reg.reg_number));
        PC = PC + sizeof(ecpu_instr_t);
        break;
    case AND:
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) =
        (REG(OP2.Reg.reg_type, OP2.Reg.reg_number) & REG(OP3.Reg.reg_type, OP3.Reg.reg_number));
        PC = PC + sizeof(ecpu_instr_t);
        break;
    case NOT:
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) = ~(REG(OP2.Reg.reg_type, OP2.Reg.reg_number));
        PC = PC + sizeof(ecpu_instr_t);
        break;
    case XOR:
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) =
        (REG(OP2.Reg.reg_type, OP2.Reg.reg_number) ^ REG(OP3.Reg.reg_type, OP3.Reg.reg_number));
        PC = PC + sizeof(ecpu_instr_t);
        break;
    case NND:
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) =
        ~(REG(OP2.Reg.reg_type, OP2.Reg.reg_number) & REG(OP3.Reg.reg_type, OP3.Reg.reg_number));
        PC = PC + sizeof(ecpu_instr_t);
        break;
    case LIM:
        if (OP1.Reg.reg_fp == 0) REG(OP1.Reg.reg_type, OP1.Reg.reg_number) = OP2.Val;
        else FP = OP2.Val;
        PC = PC + sizeof(ecpu_instr_t);
        break;
    case SBY:
    {
        uint64_t mem_address = REG(OP1.Reg.reg_type, OP1.Reg.reg_number);
        uint8_t byte_to_write = REG(OP2.Reg.reg_type, OP2.Reg.reg_number) & 0xFF;
        uint8_t* dest = reinterpret_cast<uint8_t*>(mem(mem_address));
        *dest = byte_to_write;
        PC = PC + sizeof(ecpu_instr_t);
        break;
    }
    case LBY:
    {
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number);
        uint64_t mem_address = REG(OP2.Reg.reg_type, OP2.Reg.reg_number);
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) = *reinterpret_cast<uint8_t*>(mem(mem_address));
        PC = PC + sizeof(ecpu_instr_t);
        break;
    }
    case SWD:
    {
        uint64_t mem_address = REG(OP1.Reg.reg_type, OP1.Reg.reg_number);
        uint16_t word_to_write = REG(OP2.Reg.reg_type, OP2.Reg.reg_number) & 0xFFFF;
        uint16_t* dest = reinterpret_cast<uint16_t*>(mem(mem_address));
        *dest = word_to_write;
        PC = PC + sizeof(ecpu_instr_t);
        break;
    }
    case LWD:
    {
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number);
        uint64_t mem_address = REG(OP2.Reg.reg_type, OP2.Reg.reg_number);
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) = *reinterpret_cast<uint16_t*>(mem(mem_address));
        PC = PC + sizeof(ecpu_instr_t);
        break;
    }
    case SLN:
    {
        uint64_t mem_address = REG(OP1.Reg.reg_type, OP1.Reg.reg_number);
        uint32_t long_to_write = REG(OP2.Reg.reg_type, OP2.Reg.reg_number) & 0xFFFFFFFF;
        uint32_t* dest = reinterpret_cast<uint32_t*>(mem(mem_address));
        *dest = long_to_write;
        PC = PC + sizeof(ecpu_instr_t);
        break;
    }
    case LLN:
    {
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number);
        uint32_t mem_address = REG(OP2.Reg.reg_type, OP2.Reg.reg_number);
        REG(OP1.Reg.reg_type, OP1.Reg.reg_number) = *reinterpret_cast<uint32_t*>(mem(mem_address));
        PC = PC + sizeof(ecpu_instr_t);
        break;
    }
    case SYS:
        REG(1, 31) = syscall[OP1.Val](mem(REG(1, 0)));
        PC = PC + sizeof(ecpu_instr_t);
        break; /* TODO : Syscall */
    case INT: PC = PC + sizeof(ecpu_instr_t); break; /* TODO : Interrupt */
    case RET: PC = RETADR; break;
    case TST: PC = PC + sizeof(ecpu_instr_t); break; /* TODO : Test error */
    case RST: PC = 0; break;
    case PSH:
        if (OP1.Reg.reg_ra == 0) *reinterpret_cast<uint32_t*>(mem(FP + SP)) = REG(OP1.Reg.reg_type, OP1.Reg.reg_number);
        else *reinterpret_cast<uint32_t*>(mem(FP + SP)) = RETADR;
        SP += sizeof(uint32_t);
        PC = PC + sizeof(ecpu_instr_t);
        break;
    case POP:
        SP -= sizeof(uint32_t);
        if (OP1.Reg.reg_ra == 0) REG(OP1.Reg.reg_type, OP1.Reg.reg_number) = *reinterpret_cast<uint32_t*>(mem(FP + SP));
        else RETADR = *reinterpret_cast<uint32_t*>(mem(FP + SP));

        PC = PC + sizeof(ecpu_instr_t);
        break;
    default: PC = PC + sizeof(ecpu_instr_t); break;
    }
}

void cpu_read_reg_file(ecpu_reg_file_t* reg)
{
    reg->error  = REGERR;
    reg->ra     = RETADR;
    reg->pc     = PC;
    reg->sp     = SP;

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