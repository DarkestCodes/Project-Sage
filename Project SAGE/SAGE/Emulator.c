#include <stdio.h>
#include <errno.h>
#include <string.h>

#include "SAGE.h"
#include "Compiler/EXPORT_BIN.h"

uint8_t is_signed(uint8_t ValueType, uint8_t id) {
    if (ValueType == SignedDecimalValue || (ValueType == RegisterValue && reg_is_signed[id])){
        return 1;
    } else {
        return 0;
    }
}

int check_register(CPU *sage, uint8_t id) {
    if (id >= TOTAL_REGISTERS) {
        printf("[**] Invalid register ID %u in Mov\n", id);
        return 0;
    }


    return 1;
}

int check_memory(CPU *sage, int32_t amount) {
    // Ensure 3 bytes (opcode + id + value) fit in memory starting at sage->IP
    if (sage->IP + amount >= TOTAL_MEMORY) {
        printf("[**] Memory write out of bounds at IP 0x%04X\n", sage->IP);
        return 0;
    }
    return 1;
}

void Reboot(MEM *memory, CPU *sage) {
    memory->Data[sage->IP] = 0x01;
    Clock(sage, memory);
}

void Shutdown(MEM *memory, CPU *sage) {
    memory->Data[sage->IP] = 0x02;
    Clock(sage, memory);
}

void Print(MEM *memory, CPU *sage) {
    memory->Data[sage->IP] = 0x03;
    Clock(sage, memory);
}

void Add(MEM *memory, CPU *sage, uint8_t id, uint8_t ValueType, uint8_t value) {
    if (!check_register(sage, id)) return;
    if (!check_memory(sage, 3)) return;


    uint32_t write_ptr = sage->IP;
    memory->Data[write_ptr++] = 0x04;  // MOV opcode
    memory->Data[write_ptr++] = id;    // Register ID

    if (is_signed(ValueType, value)){
        memory->Data[write_ptr++] = 1; // Signed
    } else {
        memory->Data[write_ptr++] = 0; // Unsigned
    }
    memory->Data[write_ptr++] = value; // 8-bit value

    Clock(sage, memory);
}

void Sub(MEM *memory, CPU *sage, uint8_t id, uint8_t ValueType, uint8_t value) {
    if (!check_register(sage, id)) return;
    if (!check_memory(sage, 3)) return;


    uint32_t write_ptr = sage->IP;
    memory->Data[write_ptr++] = 0x05;  // MOV opcode
    memory->Data[write_ptr++] = id;    // Register ID

    if (is_signed(ValueType, value)){
        memory->Data[write_ptr++] = 1; // Signed
    } else {
        memory->Data[write_ptr++] = 0; // Unsigned
    }
    memory->Data[write_ptr++] = value; // 8-bit value
    Clock(sage, memory);
}

void Mult(MEM *memory, CPU *sage, uint8_t id, uint8_t ValueType, uint8_t value) {
    if (!check_register(sage, id)) return;
    if (!check_memory(sage, 3)) return;


    uint32_t write_ptr = sage->IP;
    memory->Data[write_ptr++] = 0x6;  // MOV opcode
    memory->Data[write_ptr++] = id;    // Register ID

    if (is_signed(ValueType, value)){
        memory->Data[write_ptr++] = 1; // Signed
    } else {
        memory->Data[write_ptr++] = 0; // Unsigned
    }
    memory->Data[write_ptr++] = value; // 8-bit value
    Clock(sage, memory);
    Clock(sage, memory);
}

void Div(MEM *memory, CPU *sage, uint8_t id, uint8_t ValueType, uint8_t value) {
    if (!check_register(sage, id)) return;
    if (!check_memory(sage, 3)) return;


    uint32_t write_ptr = sage->IP;
    memory->Data[write_ptr++] = 0x07;  // MOV opcode
    memory->Data[write_ptr++] = id;    // Register ID

    if (is_signed(ValueType, value)){
        memory->Data[write_ptr++] = 1; // Signed
    } else {
        memory->Data[write_ptr++] = 0; // Unsigned
    }
    memory->Data[write_ptr++] = value; // 8-bit value
    Clock(sage, memory);
    Clock(sage, memory);
}

void GetMemoryUsage(MEM *memory, CPU *sage) {
    memory->Data[sage->IP] = 0x08;
    Clock(sage, memory);
}

void Jump(MEM *memory, CPU *sage, uint32_t target) {
    uint32_t write_ptr = sage->IP;

    memory->Data[write_ptr++] = 0x09;

    memory->Data[write_ptr++] = (uint8_t)(target & 0xFF);
    memory->Data[write_ptr++] = (uint8_t)(target >> 8) & 0xFF;
    memory->Data[write_ptr++] = (uint8_t)(target >> 16) & 0xFF;
    memory->Data[write_ptr++] = (uint8_t)(target >> 24) & 0xFF;

    Clock(sage, memory);
}

void Jz(MEM *memory, CPU *sage, uint32_t target) {
    uint32_t write_ptr = sage->IP;

    memory->Data[write_ptr++] = 0x0A;

    memory->Data[write_ptr++] = (uint8_t)(target & 0xFF);
    memory->Data[write_ptr++] = (uint8_t)(target >> 8) & 0xFF;
    memory->Data[write_ptr++] = (uint8_t)(target >> 16) & 0xFF;
    memory->Data[write_ptr++] = (uint8_t)(target >> 24) & 0xFF;

    Clock(sage, memory);
}

void Jnz(MEM *memory, CPU *sage, uint32_t target) {
    uint32_t write_ptr = sage->IP;

    memory->Data[write_ptr++] = 0x0B;

    memory->Data[write_ptr++] = (uint8_t)(target & 0xFF);
    memory->Data[write_ptr++] = (uint8_t)(target >> 8) & 0xFF;
    memory->Data[write_ptr++] = (uint8_t)(target >> 16) & 0xFF;
    memory->Data[write_ptr++] = (uint8_t)(target >> 24) & 0xFF;

    Clock(sage, memory);
}

void Mov(MEM *memory, CPU *sage, uint8_t id, uint8_t ValueType, uint8_t value) {
    if (!check_register(sage, id)) return;
    if (!check_memory(sage, 3)) return;

    uint32_t write_ptr = sage->IP;
    memory->Data[write_ptr++] = 0x0C;  // MOV opcode
    memory->Data[write_ptr++] = id;    // Register ID

    if (is_signed(ValueType, value)){
        memory->Data[write_ptr++] = 1; // Signed
    } else {
        memory->Data[write_ptr++] = 0; // Unsigned
    }
    memory->Data[write_ptr++] = value; // 8-bit value
    Clock(sage, memory);
}

void Reset(MEM *memory, CPU *sage) {
    memory->Data[sage->IP] = 0x0D;
    Clock(sage, memory);
}

void Shl(MEM *memory, CPU *sage, uint8_t id, uint8_t ValueType, uint8_t value) {
    if (!check_register(sage, id)) return;
    if (!check_memory(sage, 3)) return;

    uint32_t write_ptr = sage->IP;
    memory->Data[write_ptr++] = 0x0E;  // SHL opcode
    memory->Data[write_ptr++] = id;    // Target register ID

    if (is_signed(ValueType, value)) {
        memory->Data[write_ptr++] = 1; // Signed
    } else {
        memory->Data[write_ptr++] = 0; // Unsigned
    }
    memory->Data[write_ptr++] = value; // Shift amount

    Clock(sage, memory);
}

void Shr(MEM *memory, CPU *sage, uint8_t id, uint8_t ValueType, uint8_t value) {
    if (!check_register(sage, id)) return;
    if (!check_memory(sage, 3)) return;

    uint32_t write_ptr = sage->IP;
    memory->Data[write_ptr++] = 0x0F;  // SHR opcode
    memory->Data[write_ptr++] = id;    // Target register ID

    if (is_signed(ValueType, value)) {
        memory->Data[write_ptr++] = 1; // Signed
    } else {
        memory->Data[write_ptr++] = 0; // Unsigned
    }
    memory->Data[write_ptr++] = value; // Shift amount

    Clock(sage, memory);
}



void SysCall(MEM *mem, CPU *cpu) {
    uint8_t op = cpu->Register[SAX];
    uint8_t reg1 = cpu->Register[SBX];
    uint8_t reg2 = cpu->Register[SCX];
    uint8_t reg3 = cpu->Register[SDX];

    cpu->Register[SAX] = reg1;

    switch (op){
        case 0x00:
            break;
        
        case REBOOT:
            Reboot(mem, cpu);
            break;

        case KILL:
            Shutdown(mem, cpu);
            break;
        
        case PRINT:
            Print(mem, cpu);
            break;
        
        case MEMORY_USAGE:
            GetMemoryUsage(mem, cpu);
            break;

        default:
            printf("[**] Unknown SysCall Opcode 0x%02X at 0x%04X\n", op);
            exit(1);
            break;
    }
}

void execute_instruction(MEM *mem, CPU *cpu, uint8_t op, uint8_t InstructionType, uint8_t arg1, uint8_t v_arg2, uint8_t arg2){
    uint8_t value = 0;
    if (v_arg2 == RegisterValue){
        value = cpu->Register[arg2];
    } else {
        value = arg2;
    }

    switch (op) {
        case 0x00:
            break;


    // Add
        case ADD:
            Add(mem, cpu, arg1, v_arg2, value);
            break;            
    // Sub

        case SUB:
            Sub(mem, cpu, arg1, v_arg2, value);
            break;

    // Mult

        case MULT:
            Mult(mem, cpu, arg1, v_arg2, value);
            break;
    // Div
            
        case DIV:
            Div(mem, cpu, arg1, v_arg2, value);
            break;



// Register Value Operations
    // MOV 
        case MOV:
            // MOV
            Mov(mem, cpu, arg1, v_arg2, value);
            break;

    // RESET
        case RESET:
            Reset(mem, cpu);
            break;

    // CALL
        case CALL:
            if (InstructionType == ZeroArgumentValue){
                SysCall(mem, cpu);
            } else {
                // Call();
            }
            break;

// Bitwise Operations
    // Shift Left
        case SHL:
            Shl(mem, cpu, arg1, v_arg2, value);
            break;
            
    // Shift Right
            case SHR:
            Shr(mem, cpu, arg1, v_arg2, value);
            break;

        default:
            printf("[**] Unknown Opcode 0x%02X at 0x%04X\n", op);
            exit(1);
            break;
    }
}

static int parse_u8_token(const char *tok, uint8_t *out, uint8_t is_signed) {
    if (tok == NULL || *tok == '\0') {
        return 0;
    }

    char *end = NULL;
    errno = 0;
    long val = strtol(tok, &end, 10);

    if (errno != 0 || end == tok || *end != '\0') {
        return 0;
    }

    // Allow signed 8-bit (-128..127) and unsigned 8-bit (0..255)
    if (val < INT8_MIN || val > UINT8_MAX) {
        return 0;
    }
    
    if (is_signed == 0) {
        *out = (int8_t)val;
    } else {
        *out = (uint8_t)val;
    }
    return 1;
}

int execute_binary(MEM *mem, CPU *cpu, const char* Filename) {
    FILE *fp = fopen(Filename, "r");
    if (fp == NULL) {
        perror("Failed to open file");
        return 1;
    }

    char line[256];

    while (fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';

        if (line[0] == '\0') {
            continue;
        }

        char *t_op_vt = strtok(line, " ,\t");
        char *t_op    = strtok(NULL, " ,\t");
        char *t_a1_vt = strtok(NULL, " ,\t");
        char *t_a1    = strtok(NULL, " ,\t");
        char *t_a2_vt = strtok(NULL, " ,\t");
        char *t_a2    = strtok(NULL, " ,\t");


        uint8_t op_vt = -1, op = -1, a1_vt = -1;

        if (!parse_u8_token(t_op_vt, &op_vt, 1) ||
            !parse_u8_token(t_op,    &op, 1)    ||
            !parse_u8_token(t_a1_vt, &a1_vt, 1)) {
            continue;
        }

        // Check if it is a zero argument instruction
        if (a1_vt == ZeroArgumentValue){
            execute_instruction(mem, cpu, op, ZeroArgumentValue, ZeroArgumentValue, ZeroArgumentValue, ZeroArgumentValue);
            continue;
        }
        
        // Continue with two arguments instruction
        uint8_t a1 = -1, a2_vt = -1, a2 = -1;
        uint8_t is_signed = 1;
        if (a2_vt == SignedDecimalValue) {
            is_signed = 0;
        }

        if (!parse_u8_token(t_a1, &a1, 1)    ||
            !parse_u8_token(t_a2_vt, &a2_vt, 1) ||
            !parse_u8_token(t_a2, &a2, is_signed)) {
            continue;
        }

        execute_instruction(mem, cpu, op, ArgumentValue, a1, a2_vt, a2);

    }

    fclose(fp);
    return 0;
}



int main(){

    CPU *sage = createCPU();
    MEM *memory = createMemory();

    execute_binary(memory, sage, "output.bin");

    // Shutdown and free CPU & Memory pointer
    memory->Data[sage->IP] = 0x02;

    // Dump Memory before Clock
    DumpRegisters(sage);
    DumpMemory(memory);

    Clock(sage, memory);

    return 0;
}

