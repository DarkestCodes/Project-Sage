#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "EXPORT_BIN.h"

void ThrowCompilerError(const char* message, int line) {
    printf("\nAn error occured during compilation!\n");
    printf("At Line %d: %s\n", line, message);
}

int is_valid_value(const char *s, long *out_val) {
    if (s == NULL || *s == '\0') {
        return 0;
    }

    errno = 0;
    char *end = NULL;
    long val = 0;

    // 1. Binary literal: 0b... or 0B...
    if (s[0] == '0' && (s[1] == 'b' || s[1] == 'B')) {
        if (s[2] == '\0') {
            return 0; // Reject bare "0b"
        }
        val = strtol(s + 2, &end, 2);
    } else {
        // 2. Hex (0x/0X) or Decimal (base 10) via base=0
        // Note: strtol with base=0 treats a leading '0' as octal; use 10 if you
        // want "010" to be decimal 10 instead of octal 8.
        val = strtol(s, &end, 0);
    }

    if (end == s || *end != '\0' || errno == ERANGE) {
        return 0;
    }

    if (out_val != NULL) {
        *out_val = val;
    }
    return 1;
}

int get_register(const char *name) {
    if (name == NULL) {
        return -1;
    }

    size_t count = sizeof(REGISTERS) / sizeof(REGISTERS[0]);
    for (size_t i = 0; i< count; i++){
        if (strcmp(REGISTERS[i].name, name) == 0) {
            return REGISTERS[i].index;
        }
    }
    return -1;
}

int CheckSyntax(const char* op, const char* reg, const char* reg2, int line) { 
    if (op == NULL) {
        ThrowCompilerError("Missing instruction", line);
        return -1;
    }

    size_t count = sizeof(OPCODE_LIST) / sizeof(OPCODE_LIST[0]);
    for (size_t i = 0; i < count; i++) {
        if (strcmp(op, OPCODE_LIST[i]) == 0) {
            return 0;
        }
    }

    if (reg == NULL || reg2 == NULL) {
        ThrowCompilerError("Missing register/value", line);
        return -1;
    }

    if (get_register(reg) == -1){
        ThrowCompilerError("First argument has to be a register", line);
        return -1;
    }

    if (!is_valid_value(reg2, NULL)) {
        if (get_register(reg2) == -1) {
            ThrowCompilerError("Invalid value for second argument", line);
            return -1;
        }
    }

    long val = 0; 
    is_valid_value(reg2, &val);
    if (get_register(reg2) == -1){
        if (is_valid_value(reg2, NULL)) {
            int is_signed = (val >= SignedValueMinLimit && val <= SignedValueMaxLimit);
            int is_unsigned = (val > SignedValueMaxLimit && val <= UnsignedValueMaxLimit);

            if (!is_signed && !is_unsigned) {
                ThrowCompilerError("Value exceeds limit! Range (Min)-128 - (Max)255 | 8 bit values only!", line);
                return -1;
            }
        }
    }

    size_t count2 = sizeof(OPCODE_LIST_ARGS) / sizeof(OPCODE_LIST_ARGS[0]);
    for (size_t i = 0; i < count2; i++) {
        if (strcmp(op, OPCODE_LIST_ARGS[i]) == 0) {
            if (strcmp(op, "div") == 0) {
                if (is_valid_value(reg2, NULL) && val == 0){
                    ThrowCompilerError("Mathematical error! Second argument cannot be 0 | Divison by zero!", line);
                    return -1;
                }
            }
            return 0;
        }
    }
    char err_buf[128];
    snprintf(err_buf, sizeof(err_buf), "Unknown instruction '%s'", op);
    ThrowCompilerError(err_buf, line);
    return -1;
}

int CompileInstruction(FILE *out_fp, const char *op, const char *reg, const char *reg2, int line) {
    int inst = -1;
        
    if (strcmp(op, "mov") == 0) {
        inst = MOV;

    } else if (strcmp(op, "add") == 0) {
        inst = ADD;

    } else if (strcmp(op, "sub") == 0) {
        inst = SUB;

    } else if (strcmp(op, "mult") == 0) {
        inst = MULT;

    } else if (strcmp(op, "div") == 0) {
        inst = DIV;
    
    } else if (strcmp(op, "rset") == 0) {
        inst = RESET;

    } else if (strcmp(op, "sysc") == 0) {
        inst = SYSC;
    } else if (strcmp(op, "shl") == 0) {
        inst = SHL;
    } else if (strcmp(op, "shr") == 0) {
        inst = SHR;
    }
    
    int reg1_idx = get_register(reg);

    long imm_val = 0;
    int reg2_idx = -1;
    int val2_type = -1;


    if (is_valid_value(reg2, &imm_val)) {
        if (imm_val < SignedValueMinLimit || imm_val > SignedValueMaxLimit){
            val2_type = UnsignedDecimalValue;
        } else {
            val2_type = SignedDecimalValue;
        }
    } else {
        reg2_idx = get_register(reg2);
        if (reg2_idx >= 0) {
            val2_type = RegisterValue;
        }
    }

    int written = 0;
    if (reg1_idx == -1 && reg2_idx == -1){
        written = fprintf(out_fp, "%d %d %d\n",
                            SignedDecimalValue, inst, ZeroArgumentValue);
    } else {
        if (val2_type == SignedDecimalValue || val2_type == UnsignedDecimalValue) {
            written = fprintf(out_fp, "%d %d %d %d %d %ld\n",
                            SignedDecimalValue, inst, RegisterValue, reg1_idx, val2_type, imm_val);
        } else {
            written = fprintf(out_fp, "%d %d %d %d %d %d\n",
                            SignedDecimalValue, inst, RegisterValue, reg1_idx, val2_type, reg2_idx);
        }
    }

    if (written < 0) {
        perror("fprintf");
        return -1;
    }

    return 0;
}