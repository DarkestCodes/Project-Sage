#include <stdio.h>
#include <string.h>

#include "SAGE.h"

uint8_t reg_is_signed[TOTAL_REGISTERS] = {0};

CPU *createCPU() {
    printf("\n\nSAGE CPU - 8 BIT\n");
    return (CPU*)calloc(1, sizeof(CPU));
}

MEM *createMemory() {
    printf("SAGE MEMORY - %dKB - %.2fMB - %.2fGB\n\n", (TOTAL_MEMORY / 1024), (float)(TOTAL_MEMORY / 1024) / 1024, (float)(TOTAL_MEMORY / 1024) / 1024 / 1024);
    return (MEM*)calloc(1, sizeof(MEM));
}

void DumpRegisters(CPU *cpu){
    FILE *fp;

    fp = fopen("../DATA/Registers.txt", "w");
    
    fprintf(fp, "IP  : 0x%04X (%u)\n", cpu->IP, cpu->IP);
    for (size_t i = 0; i < TOTAL_REGISTERS; i++){
        fprintf(fp, "%-4s: 0x%02X (%u)\n", REG_NAMES[i], cpu->Register[i], cpu->Register[i]);
    }
    
    fclose(fp);

    printf("\n[I] Registers Dumped At 'DATA/'\n");
}

void DumpMemory(MEM *mem) {
    FILE *fp;

    fp = fopen("../DATA/Memory.smd", "w");

    for (int i = 0; i < TOTAL_MEMORY; i++) {

        if (i % 256 == 0) {
            fprintf(fp, "\nBLOCK (%d)\n", i / 256);
        }

        fprintf(fp, "%02X ", mem->Data[i]);

        if ((i + 1) % 16 == 0) {
            fprintf(fp, "\n");
        }
    }


    fclose(fp);

    printf("\n[I] Memory Dumped At 'DATA/'\n");
}

// RESET
void RESET(CPU *cpu, MEM *mem) {
    for (size_t i = 0; i < TOTAL_REGISTERS; i++) {
        cpu->Register[i] = 0;
    }
}

void reboot(CPU *cpu, MEM *mem){
    DumpRegisters(cpu);
    DumpMemory(mem);
    printf("\n[I] Rebooting\n");

    cpu->IP = 0x0;
    RESET(cpu, mem);
    memset(mem->Data, 0, TOTAL_MEMORY);
}

void Kill(CPU *cpu, MEM *mem){
    
    free(cpu);
    free(mem);
    printf("\n[I] CPU have been terminated & Memory have been freed\n");
    exit(EXIT_SUCCESS);
}

void printChar(CPU *cpu, MEM *mem) {
    
    switch (cpu->Register[SAX]){

        case 0:
            if (cpu->Register[SCX] != 0){
                if (reg_is_signed[SDX]) {
                    printf("%d%c", (int8_t)cpu->Register[SDX], (char)cpu->Register[SCX]);
                } else {
                    printf("%d%c", cpu->Register[SDX], (char)cpu->Register[SCX]);
                }
            } else {
                printf("%d", cpu->Register[SDX]);
            }
            break;
        
        case 1:
        
            if (cpu->Register[SCX] != 0){
                printf("%c%c", (char)cpu->Register[SDX], (char)cpu->Register[SCX]);
            } else {
                printf("%c", (char)cpu->Register[SDX]);
            }
            
            break;
        
        case 2:
                uint32_t val32 = ((uint32_t)cpu->Register[S1] << 24) |
                ((uint32_t)cpu->Register[S2] << 16) |
                ((uint32_t)cpu->Register[S3] << 8)  |
                (uint32_t)cpu->Register[S4];

            if (cpu->Register[SCX] != 0){
                printf("%d%c", val32, (char)cpu->Register[SCX]);
            } else {
                printf("%d", val32);
            }
            
            break;

        default:
            printf("[!!] Unknown Print Mode 0x%02X at 0x%04X\n", cpu->Register[SAX], cpu->IP);
            break;
    }

}

void TriggerSevereFault(CPU *cpu, MEM *mem) {
    reboot(cpu, mem);
    printf("\n[I] CPU Crashed - Failed To Recover! [Severe Fault]\n");
    free(cpu);
    free(mem);
    printf("\n\nHelp? Please check the console for any High/Severe Critical Errors. High & Severe Critical Errors can lead to CPU Crash!");
    exit(EXIT_FAILURE);
}

uint32_t CheckMemory(CPU *cpu, MEM *mem) {
    uint32_t in_use = 0;
    for (int i = 0; i < TOTAL_MEMORY; i++) {
        if (mem->Data[i] != 0 && mem->Data[i] != 0x01) {
            in_use++;
        } 
    }

    if (in_use >= TOTAL_MEMORY) {
        printf("\n[**] Out of memory! %d bytes / %d bytes -> (%d KB / %d KB)", in_use, TOTAL_MEMORY, (in_use / 1024), (TOTAL_MEMORY / 1024));
        TriggerSevereFault(cpu, mem);
    }

    return in_use;
}

void ADD(CPU *cpu, MEM *mem) {
    uint8_t regID = mem->Data[cpu->IP++];
    uint8_t is_signed = mem->Data[cpu->IP++];
    uint8_t value = mem->Data[cpu->IP++];

    cpu->Register[regID] += value;

    if (is_signed) {
        reg_is_signed[regID] = 1;
    } else {
        reg_is_signed[regID] = 0;
    }
}

void SUB(CPU *cpu, MEM *mem) {
    uint8_t regID = mem->Data[cpu->IP++];
    uint8_t is_signed = mem->Data[cpu->IP++];
    uint8_t value = mem->Data[cpu->IP++];

    cpu->Register[regID] -= value;

    if (is_signed) {
        reg_is_signed[regID] = 1;
    } else {
        reg_is_signed[regID] = 0;
    }
}

void MULT(CPU *cpu, MEM *mem) {
    uint8_t regID = mem->Data[cpu->IP++];
    uint8_t is_signed = mem->Data[cpu->IP++];
    uint8_t value = mem->Data[cpu->IP++];

    cpu->Register[regID] *= value;

    if (is_signed) {
        reg_is_signed[regID] = 1;
    } else {
        reg_is_signed[regID] = 0;
    }
}

void DIV(CPU *cpu, MEM *mem) {
    uint8_t regID = mem->Data[cpu->IP++];
    uint8_t is_signed = mem->Data[cpu->IP++];
    uint8_t value = mem->Data[cpu->IP++];

    if (value == 0) {
        printf("[**] Division by zero! at 0x%04X\n", cpu->IP);
        TriggerSevereFault(cpu, mem);
    }

    cpu->Register[regID] /= value;

    if (is_signed) {
        reg_is_signed[regID] = 1;
    } else {
        reg_is_signed[regID] = 0;
    }
}

void MemoryInUse(CPU *cpu, MEM *mem) {
    uint32_t usage = CheckMemory(cpu, mem);

    cpu->Register[S1] = (usage >> 24) & 0xFF; 
    cpu->Register[S2] = (usage >> 16) & 0xFF;
    cpu->Register[S3] = (usage >> 8) & 0xFF; 
    cpu->Register[S4] = usage & 0xFF;        
}

void JMP(CPU *cpu, MEM *mem) {
    uint32_t b0 = mem->Data[cpu->IP++];
    uint32_t b1 = mem->Data[cpu->IP++];
    uint32_t b2 = mem->Data[cpu->IP++];
    uint32_t b3 = mem->Data[cpu->IP++];

    uint32_t target = b0 | (b1 << 8) | (b2 << 16) | (b3 << 24);

    if (target >= TOTAL_MEMORY) {
        printf("[**] Jump target out of bounds: 0x%08X\n", target);
        TriggerSevereFault(cpu, mem);
    }

    cpu->IP = target;

}

// JUMP if SAX is Zero
void JZ(CPU *cpu, MEM *mem) {
    uint32_t b0 = mem->Data[cpu->IP++];
    uint32_t b1 = mem->Data[cpu->IP++];
    uint32_t b2 = mem->Data[cpu->IP++];
    uint32_t b3 = mem->Data[cpu->IP++];

    uint32_t target = b0 | (b1 << 8) | (b2 << 16) | (b3 << 24);
    if (cpu->Register[SAX] == 0){
        if (target >= TOTAL_MEMORY) {
            printf("[**] Jump target out of bounds: 0x%08X\n", target);
            TriggerSevereFault(cpu, mem);
        }
        cpu->IP = target;
    }
}

// JUMP if SAX is Zero
void JNZ(CPU *cpu, MEM *mem) {
    uint32_t b0 = mem->Data[cpu->IP++];
    uint32_t b1 = mem->Data[cpu->IP++];
    uint32_t b2 = mem->Data[cpu->IP++];
    uint32_t b3 = mem->Data[cpu->IP++];

    uint32_t target = b0 | (b1 << 8) | (b2 << 16) | (b3 << 24);
    if (cpu->Register[SAX] != 0){
        if (target >= TOTAL_MEMORY) {
            printf("[**] Jump target out of bounds: 0x%08X\n", target);
            TriggerSevereFault(cpu, mem);
        }
        cpu->IP = target;
    }
}

// MOV
void MOV(CPU *cpu, MEM *mem) {
    uint8_t regID = mem->Data[cpu->IP++];
    uint8_t is_signed = mem->Data[cpu->IP++];
    uint8_t value = mem->Data[cpu->IP++];

    
    cpu->Register[regID] = value;
    if (is_signed) {
        reg_is_signed[regID] = 1;
    } else {
        reg_is_signed[regID] = 0;
    }
}

// SHL
void SHL(CPU *cpu, MEM *mem) {
    uint8_t regID = mem->Data[cpu->IP++];
    uint8_t is_signed = mem->Data[cpu->IP++];
    uint8_t shift = mem->Data[cpu->IP++];

    if (shift >= 8) {
        cpu->Register[regID] = 0;
    } else {
        cpu->Register[regID] = (uint8_t)(cpu->Register[regID] << shift);
    }
    reg_is_signed[regID] = is_signed ? 1 : 0;

}
// SHR
void SHR(CPU *cpu, MEM *mem) {
    uint8_t regID = mem->Data[cpu->IP++];
    uint8_t is_signed = mem->Data[cpu->IP++];
    uint8_t shift = mem->Data[cpu->IP++];

    if (shift >= 8) {
        cpu->Register[regID] = 0;
    } else {
        cpu->Register[regID] = (uint8_t)(cpu->Register[regID] >> shift);
    }
    reg_is_signed[regID] = is_signed ? 1 : 0;
}



void Clock(CPU *cpu, MEM *mem) {
    uint8_t opcode = mem->Data[cpu->IP++];
    if (cpu->IP) CheckMemory(cpu, mem);

    switch (opcode) {
        case 0x00:
            break;
    // Power
        case 0x01: 
            reboot(cpu, mem);
            break;
        case 0x02: 
            Kill(cpu, mem);
            break;

    // Print
        case 0x03:
            printChar(cpu, mem);
            break;
    
// Achremetic Operations    
    // Add

        case 0x04:
            ADD(cpu, mem);
            break;            
    // Sub

        case 0x05:
            SUB(cpu, mem);
            break;

    // Mult

        case 0x06:
            MULT(cpu, mem);
            break;
    // Div
            
        case 0x07:
            DIV(cpu, mem);
            break;

    // Memory

        case 0x08:
            MemoryInUse(cpu, mem);
            break;

// Jump Operations
    // JUMP
        case 0x09:
            JMP(cpu, mem);
            break;

    // JZ
        case 0x0A:
            JZ(cpu, mem);
            break;
            
    // JNZ   
        case 0x0B:
            JNZ(cpu, mem);
            break;
    
// Register Value Operations
    // MOV 
        case 0x0C:
            MOV(cpu, mem);
            break;

    // RESET
        case 0x0D:
            RESET(cpu, mem);
            break;

// Bitwise operations
    // Shift left
        case 0x0E:
            SHL(cpu, mem);
            break;
    // Shift right
        case 0x0F:
            SHR(cpu, mem);
            break;

        default:
            printf("[*!] Unknown Opcode 0x%02X at 0x%04X\n", opcode, cpu->IP);
            reboot(cpu, mem);
            break;
    }

}