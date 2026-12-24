#ifndef PARSER_H
#define PARSER_H

#include <stdio.h>
#include <assert.h>
#include <ctype.h>

#include "../tree_expr/tree.h"
#include "../vars/variables.h"

#define NUM_INSTR 50

enum PARS_MES {
    PARS_MES_OK,
};

// структура одного токена
typedef struct {
    tree_node_type_t type;  // тип элемента
    tree_node_val_t val;    // значение элемента
} token_t;

// структура кода
struct code {
    token_t* tkns;       // массив токенов
    size_t p;            // указатель на текущий токен
    vars_t vrs;          // массив переменных
    size_t capacity;     // количество выделенного места
    size_t num_elems;    // количество элементов
};

// структура одного элемента массива операций
typedef struct {
    char name[WORD_LEN];
    tree_node_op op_num;
} oper;

static oper oprs[NUM_INSTR] = {
    {.name = "if", .op_num = TREE_NODE_OP_IF},
    {.name = "while", .op_num = TREE_NODE_OP_WHILE},
    {.name = "print", .op_num = TREE_NODE_OP_PRINT},
    {.name = ";", .op_num = TREE_NODE_OP_SEMIC},
    {.name = ",", .op_num = TREE_NODE_OP_COMA},
    {.name = "+", .op_num = TREE_NODE_OP_ADD},
    {.name = "-", .op_num = TREE_NODE_OP_SUB},
    {.name = "*", .op_num = TREE_NODE_OP_MUL},
    {.name = ":", .op_num = TREE_NODE_OP_DIV},
    {.name = "^", .op_num = TREE_NODE_OP_POW},
    {.name = "=", .op_num = TREE_NODE_OP_AP},
    {.name = "(", .op_num = TREE_NODE_OP_EN_BRACK},
    {.name = ")", .op_num = TREE_NODE_OP_CL_BRACK},
    {.name = "{", .op_num = TREE_NODE_OP_EN_BD},
    {.name = "}", .op_num = TREE_NODE_OP_CL_BD},
    {.name = ">", .op_num = TREE_NODE_OP_MORE},
    {.name = "<", .op_num = TREE_NODE_OP_LESS},
    {.name = "==", .op_num = TREE_NODE_OP_EQ},
    {.name = "!=", .op_num = TREE_NODE_OP_NOT_EQ},
    {.name = "?", .op_num = TREE_NODE_OP_HLT},
    {.name = "$", .op_num = TREE_NODE_OP_END},
};


node_t* get_expr(code* cd);
node_t* get_if(code* cd);
node_t* get_op(code* cd);
node_t* get_while(code* cd);
node_t* get_comp(code* cd);
node_t* get_num(code* cd);
node_t* get_var(code* cd);
node_t* get_print(code* cd);
node_t* get_pow(code* cd);
node_t* get_approp(code* cd);
node_t* get_addit(code* cd);
node_t* get_multip(code* cd);
node_t* get_brack(code* cd);
PARS_MES code_ctor(code** cd);
PARS_MES code_dtor(code** cd, node_t** node);
PARS_MES rd_tokens(FILE* code_file, code* cd);
int syntax_error(int line);

#endif