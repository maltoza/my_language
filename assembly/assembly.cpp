#include <stdio.h>

#include "../assembly/assembly.h"
#include "tree.h"
#include "../processor/proc/proc.h"


ASSEMBLY_MES asm_ctor (asm_t** asmb) {
    (*asmb) = (asm_t*)calloc(1, sizeof(asm_t));
    (*asmb)->num_labs = 0;
    (*asmb)->num = 0;
    (*asmb)->vrs = (vars_t*)calloc(1, sizeof(vars_t));

    return ASSEMBLY_MES_OK;
}

// запись в ассемблер файл
ASSEMBLY_MES write_file(code* cd, asm_t* asmb, node_t* nd, char* filename) {
    FILE* file = fopen(filename, "w");
    write_file_recurs(cd, asmb, nd, file);
    fprintf(file, "HLT\n");

    fclose(file);
    return ASSEMBLY_MES_OK;
}

ASSEMBLY_MES write_file_recurs(code* cd, asm_t* asmb, node_t* nd, FILE* file) {
    int i = 0;
    if (nd->elem.type == TREE_NODE_T_NUM) {
        fprintf(file, "PUSH %g\n", nd->elem.val.val_num);
        return ASSEMBLY_MES_OK;
    } else if (nd->elem.type == TREE_NODE_T_VAR) {
        char r = 'A';
        int var_id;
        var_add_name(asmb->vrs, cd->vrs.vr[nd->elem.val.val_var_id].name, &var_id);
        r += var_id;
        asmb->vrs->vr[var_id].reg_num = var_id;
        fprintf(file, "PUSH R%cX\n", r);
        return ASSEMBLY_MES_OK;
    }

    // запись hlt prt
    if (nd->elem.type == TREE_NODE_T_OP) {
        if (nd->elem.val.val_op == TREE_NODE_OP_PRINT) {
            //TODO в переменную - сроку (0 1 2 реш) щзаписывать количество решений (в завис от енама)
            if (nd->branch_ptr[0]->elem.type == TREE_NODE_T_OP && nd->branch_ptr[0]->elem.val.val_op == TREE_NODE_OP_COMA) {
                // мб find надо сделать
                fprintf(file, "PRT %.0f\n", nd->branch_ptr[0]->branch_ptr[0]->elem.val.val_num);
                if (nd->branch_ptr[0]->branch_ptr[1]->elem.type == TREE_NODE_T_VAR) {
                    int var_id;
                    var_add_name(asmb->vrs, cd->vrs.vr[ nd->branch_ptr[0]->branch_ptr[1]->elem.val.val_var_id].name, &var_id);
                    fprintf(file, "PUSH R%cX\n", 'A' + asmb->vrs->vr[var_id].reg_num);                
                } else {
                    fprintf(file, "PUSH %d\n", nd->branch_ptr[0]->branch_ptr[1]->elem.val.val_num);
                }
                fprintf(file, "OUT\n");
            } else {
                fprintf(file, "PRT %.0f\n", nd->branch_ptr[0]->elem.val.val_num);
            }
            return ASSEMBLY_MES_OK;
        } else if (nd->elem.val.val_op == TREE_NODE_OP_HLT) {
            fprintf(file, "HLT\n");
            return ASSEMBLY_MES_OK;
        } else if (nd->elem.val.val_op == TREE_NODE_OP_AP) {
            write_file_recurs(cd, asmb, nd->branch_ptr[1], file);
            char r = 'A';
            int var_id = 0;
            var_add_name(asmb->vrs, cd->vrs.vr[nd->branch_ptr[0]->elem.val.val_var_id].name, &var_id); // TODO сделана замена отн рабочей версии add на find
            r += var_id;
            asmb->vrs->vr[var_id].reg_num = var_id;
            fprintf(file, "POP R%cX\n", r);
            return ASSEMBLY_MES_OK;
        } else if (nd->elem.val.val_op == TREE_NODE_OP_MORE || nd->elem.val.val_op == TREE_NODE_OP_LESS
                    || nd->elem.val.val_op == TREE_NODE_OP_EQ || nd->elem.val.val_op == TREE_NODE_OP_NOT_EQ) {
            asmb->lbs[asmb->num_labs] = asmb->num;
            i = asmb->lbs[asmb->num_labs];
            asmb->num++;
            asmb->num_labs++; // TODO придумать че нить
        }
    }

    if (nd->branch_ptr[0] != NULL) write_file_recurs(cd, asmb, nd->branch_ptr[0], file);
    if (nd->elem.val.val_op != TREE_NODE_OP_POW) {
        if (nd->branch_ptr[1] != NULL) write_file_recurs(cd, asmb, nd->branch_ptr[1], file);
    }

    if (nd->elem.type == TREE_NODE_T_OP) {
        // переход к метке сравнения
        if (nd->elem.val.val_op == TREE_NODE_OP_MORE) {
            fprintf(file, "JBE %d:\n", i);
        } else if (nd->elem.val.val_op == TREE_NODE_OP_LESS) {
            fprintf(file, "JAE %d:\n", i);
        } else if (nd->elem.val.val_op == TREE_NODE_OP_EQ) {
            fprintf(file, "JNE %d:\n", i);
        } else if (nd->elem.val.val_op == TREE_NODE_OP_NOT_EQ) {
            fprintf(file, "JE %d:\n", i);
        }
    }

    // выход из if'а 
    if (nd->elem.type == TREE_NODE_T_OP) {
        if (nd->elem.val.val_op == TREE_NODE_OP_IF) {
            asmb->num_labs--;
            fprintf(file, "%d:\n", asmb->lbs[asmb->num_labs]);
        }
    }

    // обработка узлов числа переменной (с null ветками)
    
    
    // обработка узлов операций
    if (nd->elem.type == TREE_NODE_T_OP) {
        // распечатка функций
        if (nd->elem.val.val_op == TREE_NODE_OP_ADD) {
            fprintf(file, "ADD\n");
        } else if (nd->elem.val.val_op == TREE_NODE_OP_SUB) {
            fprintf(file, "SUB\n");
        } else if (nd->elem.val.val_op == TREE_NODE_OP_MUL) {
            fprintf(file, "MUL\n");
        } else if (nd->elem.val.val_op == TREE_NODE_OP_DIV) {
            fprintf(file, "DIV\n");
        } else if (nd->elem.val.val_op == TREE_NODE_OP_POW) {
            fprintf(file, "SQRT\n");
        } else if (nd->elem.val.val_op == TREE_NODE_OP_HLT) {
            fprintf(file, "HLT\n");
        }
    }

    return ASSEMBLY_MES_OK;
}