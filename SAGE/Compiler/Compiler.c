#include <stdio.h> 
#include <stdlib.h>
#include <string.h>

#include "EXPORT_BIN.h"

int main() {

    FILE *fp = fopen("Codes/main.sasm", "r");
    if (fp == NULL) {
        perror("Error opening file!");
        return 1;
    }

    char line[256];
    int line_index = 0;
    int errors = 0;


    // Syntax Check
    while (fgets(line, sizeof(line), fp) != NULL) {
        line_index++;
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0' || strncmp(line, "//", 2) == 0 || line[0] != ' ' && line[0] != '\t') {
            continue;

        } else {

            char *op = strtok(line, " \t");
            char *arg1 = strtok(NULL, ", \t");
            char *arg2 = strtok(NULL, ", \t");

            if (op == NULL) {
                continue;
            }

            if (CheckSyntax(op, arg1, arg2, line_index) == -1) errors++; 
            
        }
    }

    if (errors){

        printf("\nFailed to compile instructions! Exiting with %d errors!", errors);
        exit(1);
    }
    printf("Compiling...\n");
    rewind(fp);
    line_index = 0;

    FILE *out_fp = fopen("output.bin", "w");
    if (out_fp == NULL) {
        perror("Failed to open output.bin");
        fclose(fp);
        return 1;
    }

    // Compile Instructions
    int compile_failed = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        line_index++;
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0' || strncmp(line, "//", 2) == 0) {
            continue;
        }

        if (line[0] != ' ' && line[0] != '\t') {
            char *func = strtok(line, " \t:");
            if (func != NULL) {
                printf("%s\n", func);
            }
        } else {
            char *op = strtok(line, " \t");
            char *arg1 = strtok(NULL, ", \t");
            char *arg2 = strtok(NULL, ", \t");

            // Check if op code & arg1 & arg2 is null
            if (op == NULL) {
                continue;
            }

            if (arg1 != NULL && strcmp(arg1, "//") == 0) {
                arg1 = NULL;
            }
            if (arg2 != NULL && strcmp(arg2, "//") == 0) {
                arg2 = NULL;
            }
            if (arg1 == NULL) {
                arg2 = NULL;
            }

            printf("\top= %s", op);
            if (arg1 != NULL) printf(" | arg1= %s", arg1);
            if (arg2 != NULL) printf(" | arg2= %s", arg2);
            printf("\n");

            if (CompileInstruction(out_fp, op, arg1, arg2, line_index) != 0) {
                compile_failed = 1;
                break;
            }
        }
    }

    if (fclose(out_fp) != 0) {
        perror("Failed to close!");
        return -1;
    }

    if (!compile_failed) {
        printf("Compilation Complete!\n");
    }

    
    if (ferror(fp)) {
        perror("Error while reading file!");
        fclose(fp);
        return 1;
    }
    
    
    fclose(fp);
    return 0;
}

