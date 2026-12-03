#ifndef SAGE_H
#define SAGE_H

#include <stdint.h>
#include <stdlib.h>

#define TOTAL_MEMORY (1024 * 1024 * 1) // This evaluates to 1 megabyte



// Sage CPU

typedef enum {
    SAX,
    SBX,
    SCX,
    SDX,
    SXX,
    S1,
    S2,
    S3,
    S4,
    S5,
    S6,
    S7,
    S8,
    TOTAL_REGISTERS 
} RegisterID;


typedef struct SAGE_MEM
{
    unsigned char Data[TOTAL_MEMORY];
    
} MEM;

typedef struct SageCPU
{
    uint8_t Register[TOTAL_REGISTERS];
    
    uint32_t IP; // Instruction Pointer
} CPU;


static const char *REG_NAMES[] = {
    "SAX", "SBX", "SCX", "SDX", "SXX",
    "S1",  "S2",  "S3",  "S4",  "S5",  "S6",  "S7",  "S8"
};

extern uint8_t reg_is_signed[TOTAL_REGISTERS];

CPU *createCPU(void);
MEM *createMemory(void);

void DumpRegisters(CPU *cpu);
void DumpMemory(MEM *mem);
void Clock(CPU *cpu, MEM *mem);

#endif