#include <assert.h>
#include "parser.h"

#define NUM_LEN 50

// TODO RETURN_ERROR() print_error() через свитч сделать вывод ошибок (вместо syntax error)


int syntax_error(int line) {
    printf("\n%d\n", line);
    abort();
}


node_t* get_expr(const char* str) {
    s = str;
    char filename_svg[WORD_LEN];
    p = 0;
    node_elem_t new_elem;
    node_t* val = get_op();
    while (s[p] != '$') {
        node_t* val2 = get_op();
        new_elem.type = TREE_NODE_T_OP;
        new_elem.val.val_op = TREE_NODE_OP_SEMIC;
        val = tree_node_new(&new_elem, val, val2);
        tree_get_graph(filename_svg, val, &vrs);
    }
    
    return val;
}

node_t* get_if(void) {
    node_elem_t new_elem;
    p+=2;
    if (s[p] != '(') syntax_error(__LINE__);
    p++;
    node_t* val = get_comp();
    if (s[p] != ')') syntax_error(__LINE__);
    p++;
    node_t* val2 = get_op();

    new_elem.type = TREE_NODE_T_OP;
    new_elem.val.val_op = TREE_NODE_OP_IF;

    return tree_node_new(&new_elem, val, val2);
}

node_t* get_op(void) {
    node_t* val;
    if (s[p] == 'i' && s[p+1] == 'f' && !isalpha(s[p+2]) && !isdigit(s[p+2])) {
        val = get_if();
    } else if (s[p] == 'w' && s[p+1] == 'h' && s[p+2] == 'i' 
        && s[p+3] == 'l' && s[p+4] == 'e' && !isalpha(s[p+5]) && !isdigit(s[p+5])) {
            val = get_while();
    } else {
        val =  get_approp();
    }

    return val;
}

node_t* get_while(void) {
    node_elem_t new_elem;
    p += 5;

    if (s[p] != '(') syntax_error(__LINE__);
    p++;
    node_t* val = get_comp();
    if (s[p] != ')') syntax_error(__LINE__);
    p++;
    node_t* val2 = get_op();

    new_elem.type = TREE_NODE_T_OP;
    new_elem.val.val_op = TREE_NODE_OP_WHILE;

    return tree_node_new(&new_elem, val, val2);

}

node_t* get_comp(void) {
    node_t* val;
    node_elem_t new_elem;
    node_t* val2;
    if (isdigit(s[p])) val = get_num();
    else if (isalpha(s[p])) val = get_var();
    else syntax_error(__LINE__);

    if (s[p] == '>') new_elem.val.val_op = TREE_NODE_OP_MORE;
    else if (s[p] == '<') new_elem.val.val_op = TREE_NODE_OP_LESS;
    else if (s[p] == '=' && s[p+1] == '=') new_elem.val.val_op = TREE_NODE_OP_EQ;
    else syntax_error(__LINE__);
    p++;

    new_elem.type = TREE_NODE_T_OP;
    
    if (isdigit(s[p])) val2 = get_num();
    else if (isalpha(s[p])) val2 = get_var();
    else syntax_error(__LINE__);

    return tree_node_new(&new_elem, val, val2);
}

node_t* get_approp(void) {
    node_elem_t new_elem;
    node_t* val = get_var();
    if (s[p] != '=') syntax_error(__LINE__);
    p++;
    node_t* val2 = get_addit();
    if (s[p] != ';') syntax_error(__LINE__);
    p++;
    new_elem.type = TREE_NODE_T_OP;
    new_elem.val.val_op = TREE_NODE_OP_AP;

    return tree_node_new(&new_elem, val, val2);
}

node_t* get_num(void) {
    char num[NUM_LEN] = {};
    size_t count_points = 0;
    int i = 0;
    while (('0' <= s[p] && s[p] <= '9') || s[p] == '.') {
        if (s[p] == '.') count_points++;
        if (count_points > 1) syntax_error(__LINE__);
        else {
            num[i] = s[p];
            p++;
            i++;
        }
    }

    node_elem_t new_node_elem;
    new_node_elem.type = TREE_NODE_T_NUM;
    char *res;
    new_node_elem.val.val_num = strtod(num, &res);
    if (*res != '\0') syntax_error(__LINE__); 

    return tree_node_new(&new_node_elem, NULL, NULL);
}


node_t* get_var(void) {
    char var[NUM_LEN] = {};
    int i = 0;
    while (('0' <= s[p] && s[p] <= '9') || ('a' <= s[p] && s[p] <= 'z') || ('A' <= s[p] && s[p] <= 'Z')) {
        var[i] = s[p];
        p++;
        i++;
    }

    node_elem_t new_node_elem;
    new_node_elem.type = TREE_NODE_T_VAR;
    var_add_name(&vrs, var, &(new_node_elem.val.val_var_id));

    return tree_node_new(&new_node_elem, NULL, NULL);
}


node_t* get_addit(void) {
    node_t* val = get_multip();
    node_elem_t new_elem = {};
    while (s[p] == '+' || s[p] == '-') {
        int op = s[p];
        p++;
        node_t* val2 = get_multip();
        new_elem.type = TREE_NODE_T_OP;
        if (op == '+') {
            new_elem.val.val_op = TREE_NODE_OP_ADD;
            //val = val + val2;
        }
        else if (op == '-') {
            new_elem.val.val_op = TREE_NODE_OP_SUB;         
            //val -= val2;
        }
        else syntax_error(__LINE__);
        
        val = tree_node_new(&new_elem, val, val2);
    }

    return val;
}

node_t* get_multip(void) {
    node_t* val = get_brack();
    node_elem_t new_elem;
    while (s[p] == '*' || s[p] == ':') {
        int op = s[p];
        p++;
        node_t* val2 = get_brack();
        new_elem.type = TREE_NODE_T_OP;
        if (op == '*') new_elem.val.val_op = TREE_NODE_OP_MUL;
        else if (op == ':') new_elem.val.val_op = TREE_NODE_OP_DIV;
        else syntax_error(__LINE__);

        val = tree_node_new(&new_elem, val, val2);
    }

    return val;
}

node_t* get_brack(void) {
    if (s[p] == '(') {
        p++;
        node_t* val = get_addit();
        assert(s[p] == ')');
        p++;
        return val;
    }
    if ('0' <= s[p] && s[p] <= '9') return get_num();
    if (('a' <= s[p] && s[p] <= 'z') || ('A' <= s[p] && s[p] <= 'Z')) return get_var();
}


// считывание кода, создание массива токенов
PARS_MES rd_tokens(FILE* code_file, code* cd) {
    char val[WORD_LEN] = {};
    char c;
    tree_node_type_t tk_type = TREE_NODE_T_NONE;
    tree_node_op tk_val;
    int var_id;
    char* end;
    size_t i = 0;
    size_t count_points = 0;
    while ((c = getc(code_file)) != EOF) {
        if (c == ';') {
            tk_type = TREE_NODE_T_OP;
            tk_val = TREE_NODE_OP_SEMIC;
        }
        // если не пробельный символ или конец строки
        if (!isspace(c)) {
            // первичное определение типа токена (строка пустая)
            if (i == 0) {
                if (isalpha(c)) {
                    tk_type = TREE_NODE_T_VAR;
                } else if (isdigit(c)) {
                    tk_type = TREE_NODE_T_NUM;
                }else if (c == ';' || c == '(' || c == ')' || c == '$' || c == '=' || c =='+') {
                    tk_type = TREE_NODE_T_OP;
                } else {
                    syntax_error(__LINE__);
                }
            }
            // считывание значения токена
            switch (tk_type) {
                case TREE_NODE_T_NUM:
                    while (('0' <= c && c <= '9') || c == '.') {
                        if (c == EOF) syntax_error(__LINE__);
                        if (c == '.') count_points++;
                        if (count_points > 1) syntax_error(__LINE__);
                        else {
                            val[i] = c;
                            i++;
                        }
                        c = getc(code_file);
                    }
                    count_points = 0;
                    break;
                case TREE_NODE_T_VAR: 
                    val[i] = c;
                    i++;
                    break;
                case TREE_NODE_T_OP:
                    val[i] = c;
                    i++;
                    c = getc(code_file);
                default:
                    break;
                }
        } 
        if (isspace(c) || c == EOF) {
            if (cd->capacity >= sizeof(cd->tkns)) {
                cd->tkns = (token_t*)realloc(cd->tkns, 2 * cd->capacity);
                if (cd->tkns == NULL) syntax_error(__LINE__);
                cd->capacity = 2 * cd->capacity;
            }

            if (tk_type == TREE_NODE_T_VAR || tk_type == TREE_NODE_T_OP) {
                if (!strcmp(val, "if")) {
                    tk_type = TREE_NODE_T_OP;
                    tk_val = TREE_NODE_OP_IF;
                } else if (!strcmp(val, ";")) {
                    tk_type = TREE_NODE_T_OP;
                    tk_val = TREE_NODE_OP_SEMIC;
                } else if (!strcmp(val, "+")) {
                    tk_type = TREE_NODE_T_OP;
                    tk_val = TREE_NODE_OP_ADD;
                } else if (!strcmp(val, "=")) {
                    tk_type = TREE_NODE_T_OP;
                    tk_val = TREE_NODE_OP_AP;
                } else if (!strcmp(val, "(")) {
                    tk_type = TREE_NODE_T_OP;
                    tk_val = TREE_NODE_OP_EN_BRACK;
                } else if (!strcmp(val, ")")) {
                    tk_type = TREE_NODE_T_OP;
                    tk_val = TREE_NODE_OP_CL_BRACK;
                } else if (!strcmp(val, "$")) {
                    tk_type = TREE_NODE_T_OP;
                    tk_val = TREE_NODE_OP_END;
                }
            }
            
            switch (tk_type) {
                case TREE_NODE_T_NUM:
                    cd->tkns[cd->p].val.val_num = strtod(val, &end);
                    break;
                case TREE_NODE_T_OP:
                    cd->tkns[cd->p].val.val_op = tk_val;
                    break;
                case TREE_NODE_T_VAR:
                    var_add_name(&cd->vrs, val, &var_id);
                    cd->tkns[cd->p].val.val_var_id = var_id;
                    break;
                default:
                    syntax_error(__LINE__);
                    break;
            }
            
            cd->tkns[cd->p].type = tk_type;
            cd->p++;
            i = 0;
            memset(val, '\0', sizeof(val));
        }
    }

    return PARS_MES_OK;
}

PARS_MES code_ctor(code** cd) {
    *cd = (code*)calloc(1, sizeof(code));
    (*cd)->tkns = (token_t*)calloc(1, sizeof(token_t));
    (*cd)->capacity = sizeof((*cd)->tkns);
    (*cd)->p = 0;
    (*cd)->vrs = {};

    return PARS_MES_OK;
}


int main(void) {
    //system("del /Q Graphviz\\*.gv");
    //system("del /Q Graphviz\\*.svg");
    printf("\n\n\n");  
    code* cd;
    FILE* file = fopen("expr.txt", "r");
    if (file == NULL) syntax_error(__LINE__);
    code_ctor(&cd);

    rd_tokens(file, cd);

    for (int i = 0; i < cd->p; i++) {
        printf("%d %d\n", cd->tkns[i].type, cd->tkns[i].val.val_num);
    }

    //node_t* res = get_expr(cd);

    return 0;
}
