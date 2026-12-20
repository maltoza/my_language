#include <stdio.h>
#include <assert.h>
#include <ctype.h>

#include "../tree_expr/tree.h"
#include "../vars/variables.h"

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
};

node_t* get_expr(code* cd);
node_t* get_if(code* cd);
node_t* get_op(code* cd);
node_t* get_while(code* cd);
node_t* get_comp(code* cd);
node_t* get_num(code* cd);
node_t* get_var(code* cd);
node_t* get_approp(code* cd);
node_t* get_addit(code* cd);
node_t* get_multip(code* cd);
node_t* get_brack(code* cd);
PARS_MES code_ctor(code** cd);
PARS_MES rd_tokens(FILE* code_file, code* cd);
int syntax_error(int line);