#pragma once
#pragma pack(push, 1)

#include <stdint.h>
#include <stddef.h>

typedef union
{
	uint32_t Val;
	struct
	{
		uint32_t reg_number  :5;
		uint32_t reg_type	 :1;
		uint32_t reg_ra      :1;
		uint32_t reg_fp      :1;
		uint32_t reg_sp		 :1;
		uint32_t ZERO        :23;
	} Reg;
} ecpu_operand_t;

typedef struct
{
	uint8_t  opcode;
	ecpu_operand_t op1;
	ecpu_operand_t op2;
	ecpu_operand_t op3;
} ecpu_instr_t;

typedef struct
{
	uint32_t registers[2][32];
	uint32_t pc;
	uint32_t ra;
	uint32_t sp;
	uint32_t fp;
	uint32_t error;
} ecpu_reg_file_t;

typedef uint32_t (*ecpu_syscall_func_t)(void*);

typedef enum
{
	_ERR = 0x00, /* Error opcode */
	_NOP = 0x01, /* No Operation */
	_SUM = 0x02, /* Sum */
	_SUB = 0x03, /* Subtract */
	_MUL = 0x04, /* Multiply */
	_DIV = 0x05, /* Divide */
	_MOV = 0x06, /* Move register */
	_JMP = 0x07, /* Jump unconditioned */
	_JLT = 0x08, /* Jump on less than */
	_JEQ = 0x09, /* Jump on equal */
	_JNE = 0x0A, /* Jump on not equal */
	_JGT = 0x0B, /* Jump on greater than */
	_JAL = 0x0C, /* Jump and link */
	_NOR = 0x0D, /* Logic NOR */
	_ORR = 0x0E, /* Logic OR */
	_AND = 0x0F, /* Logic AND */
	_NOT = 0x10, /* Logic NOT */
	_XOR = 0x11, /* Logic XOR */
	_NND = 0x12, /* Logic NAND */
	_LIM = 0x13, /* Load Immediate to register */
	_SBY = 0x14, /* Store 1 byte to memory */
	_LBY = 0x15, /* Load 1 byte from memory*/
	_SWD = 0x16, /* Store 1 word (2 bytes) to memory */
	_LWD = 0x17, /* Load 1 word (2 bytes) from memory */
	_SLN = 0x18, /* Store 1 long (4 bytes) to memory */
	_LLN = 0x19, /* Load 1 long (4 bytes) from memory */
	_SYS = 0x1A, /* Syscall */
	_INT = 0x1B, /* SW Interrupt */
	_RET = 0x1C, /* Return to caller */
	_TST = 0x1D, /* Test error */
	_RST = 0x1E, /* HW Reset */
	_PSH = 0x1F, /* Push to stack */
	_POP = 0x20, /* Pop from stack */
	_JRG = 0x21, /* Jump to register value */
	_SHL = 0x22, /* Shift left register */
	_SHR = 0x23, /* Shift right register */
	OPCODE_SIZE
} ecpu_opcode_t;

typedef enum
{
	ERR_NO_ERROR	= 0x0000000000000000, /* No error */
	ERR_ZERO_INSTR  = 0x0000000000000001, /* Decoded 0x00 opcode */
	ERR_ILLG_INSTR  = 0x0000000000000002, /* Decoded unknown opcode */
	ERR_UNVALID_PTR = 0x0000000000000004, /* Malformed instruction */
	ERR_PC_OOB      = 0x0000000000000008, /* Dereferenced invalid pointer from memory */
	ERR_RF_OOB      = 0x0000000000000010, /* Decoded unknown register operand */
	ERR_ALU_INV_OP  = 0x0000000000000020, /* Decoded invalid ALU operation, never raised because ALU_OP invalid is before intercepted as invalid opcode (ALU has the same opcodes as CPU) */
	ERR_ZERO_DIV    = 0x0000000000000040, /* Division by zero */
	ERR_OVERFLOW    = 0x0000000000000080, /* Overflow in arithmetic operation */
	ERR_UNDERFLOW   = 0x0000000000000100  /* Underflow in arithmetic operation */
} ecpu_errcode_t;


typedef enum
{
	SYSCALL_PRINT = 0x00,
	SYSCALL_VSYNC = 0x01,
	SYSCALL_KEYPR = 0x02,
	SYSCALL_TICKS = 0x03,
	SYSCALL_SLEEP = 0x04,

	SYSCALL_SIZE
} ecpu_syscall_t;

void cpu_set_ext_program_counter(uint32_t pc_val);
void cpu_read_reg_file(ecpu_reg_file_t* reg);
const char* cpu_opcode_to_name(ecpu_opcode_t opcode);

void cpu_init();
void fetch();
void decode();
void execute();

#pragma pack(pop)