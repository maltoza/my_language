#include <stdio.h>
#include <assert.h>
#include <ctype.h>

#include "../tree_expr/tree.h"
#include "../vars/variables.h"

enum PARS_MES {
    PARS_MES_OK,
};

const char* s;
int p;
vars_t vrs;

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

node_t* get_expr(const char* str);
node_t* get_if(void);
node_t* get_op(void);
node_t* get_while(void);
node_t* get_comp(void);
node_t* get_num(void);
node_t* get_var(void);
node_t* get_approp(void);
node_t* get_addit(void);
node_t* get_multip(void);
node_t* get_brack(void);
PARS_MES rd_tokens(FILE* code_file, code* cd);
int syntax_error(int line);