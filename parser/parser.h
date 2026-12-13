#include <stdio.h>
#include <assert.h>

#include "../tree_expr/tree.h"
#include "../vars/variables.h"

node_t* get_expr(const char* str);
node_t* get_num(void);
node_t* get_var(void);
node_t* get_approp(void);
node_t* get_addit(void);
node_t* get_multip(void);
node_t* get_brack(void);
int syntax_error(int line);