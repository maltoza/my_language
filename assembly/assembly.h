#ifndef ASSEMBLY_H
#define ASSEMBLY_H


#include <stdio.h>

#include "../tree_expr/tree.h"
#include "../parser/parser.h"
#include "../vars/variables.h"

typedef enum {
    ASSEMBLY_MES_OK,
} ASSEMBLY_MES;

typedef struct {
    size_t num_labs;
    vars_t* vrs;
    size_t num;
    int lbs[100];
}  asm_t;

ASSEMBLY_MES asm_ctor (asm_t** asmb);
ASSEMBLY_MES write_file(code* cd, asm_t* asmb, node_t* nd, char* filename);
ASSEMBLY_MES write_file_recurs(code* cd, asm_t* asmb, node_t* nd, FILE* file);
#endif // ASSEMBLY_H