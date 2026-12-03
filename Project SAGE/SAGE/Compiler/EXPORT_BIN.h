#ifndef EXPORT_BIN_H
#define EXPORT_BIN_H

#define UnsignedValueMinLimit 0
#define UnsignedValueMaxLimit 255

#define SignedValueMinLimit -128
#define SignedValueMaxLimit 127


typedef struct {
    const char *name;
    int index;
} RegisterEntry;

static const RegisterEntry REGISTERS[] = {
    { "SAX", 0 },
    { "SBX", 1 },
    { "SCX", 2 },
    { "SDX", 3 },
    { "SXX", 4 },
    { "S1",  5 },
    { "S2",  6 },
    { "S3",  7 },
    { "S4",  8 },
    { "S5",  9 },
    { "S6",  10 },
    { "S7",  11 },
    { "S8",  12 }
};

static const char *const OPCODE_LIST[] = {
    "rset", "call"
};

// Add functions to call !

static const char *const OPCODE_LIST_ARGS[] = {
    "mov", "add", "sub", "mult", "div", "call", "shl", "shr"
};

enum {
    REBOOT = 1,
    KILL,

    PRINT,

    
    // ARCHETMICAL
    ADD,
    SUB,
    MULT, 
    DIV,
    
    // FETCH MEMORY
    MEMORY_USAGE,
    
    // Jumps
    JMP,
    JZ,
    JNZ,
    
    MOV,

    // Zero Argument    
    RESET,
    CALL,

    // Bitwise operations
    SHL,
    SHR,
};

enum {
    RegisterValue,
    SignedDecimalValue,
    UnsignedDecimalValue,
    ArgumentValue,
    ZeroArgumentValue,
};


int CheckSyntax(const char* op, const char* reg, const char* reg2, int line);
int CompileInstruction(FILE *out_fp, const char* op, const char* reg, const char* reg2, int line);

#endif