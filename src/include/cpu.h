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
		uint32_t ZERO        :25;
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
	uint32_t error;
} ecpu_reg_file_t;

typedef uint32_t (*ecpu_syscall_func_t)(void*);

typedef enum
{
	ERR = 0x00, /* Error opcode */
	NOP = 0x01, /* No Operation */
	SUM = 0x02, /* Sum */
	SUB = 0x03, /* Subtract */
	MUL = 0x04, /* Multiply */
	DIV = 0x05, /* Divide */
	MOV = 0x06, /* Move register */
	JMP = 0x07, /* Jump unconditioned */
	JLT = 0x08, /* Jump on less than */
	JEQ = 0x09, /* Jump on equal */
	JNE = 0x0A, /* Jump on not equal */
	JGT = 0x0B, /* Jump on greater than */
	JAL = 0x0C, /* Jump and link */
	NOR = 0x0D, /* Logic NOR */
	ORR = 0x0E, /* Logic OR */
	AND = 0x0F, /* Logic AND */
	NOT = 0x10, /* Logic NOT */
	XOR = 0x11, /* Logic XOR */
	NND = 0x12, /* Logic NAND */
	LIM = 0x13, /* Load Immediate to register */
	SBY = 0x14, /* Store 1 byte to memory */
	LBY = 0x15, /* Load 1 byte from memory*/
	SWD = 0x16, /* Store 1 word (2 bytes) to memory */
	LWD = 0x17, /* Load 1 word (2 bytes) from memory */
	SLN = 0x18, /* Store 1 long (4 bytes) to memory */
	LLN = 0x19, /* Load 1 long (4 bytes) from memory */
	SYS = 0x1A, /* Syscall */
	INT = 0x1B, /* SW Interrupt */
	RET = 0x1C, /* Return to caller */
	TST = 0x1D, /* Test error */
	RST = 0x1E, /* HW Reset */
	PSH = 0x1F, /* Push to stack */
	POP = 0x20, /* Pop from stack */
	MAL = 0x21, /* Mem Alloc */
	MFR = 0x22, /* Mem Free */
	OPCODE_SIZE
} ecpu_opcode_t;

typedef enum
{
	NO_ERROR		= 0x0000000000000000, /* No error */
	ERR_ZERO_INSTR  = 0x0000000000000001, /* Decoded 0x00 opcode */
	ERR_ILLG_INSTR  = 0x0000000000000002, /* Decoded unknown opcode */
	ERR_MLFM_INSTR  = 0x0000000000000004, /* Malformed instruction */
	ERR_UNVALID_PTR = 0x0000000000000008, /* Dereferenced invalid pointer from memory */
	ERR_PC_OOB      = 0x0000000000000010, /* Program Counter out of bounds for current program */
	ERR_RF_OOB      = 0x0000000000000020, /* Decoded unknown register operand */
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

void cpu_read_reg_file(ecpu_reg_file_t* reg);
const char* cpu_opcode_to_name(ecpu_opcode_t opcode);

void cpu_init();
void fetch();
void decode();
void execute();

#pragma pack(pop)