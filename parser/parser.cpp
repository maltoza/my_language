#include <assert.h>
#include "parser.h"

#define NUM_LEN 50

// TODO RETURN_ERROR() print_error() через свитч сделать вывод ошибок (вместо syntax error)


int syntax_error(int line) {
    printf("\n%d\n", line);
    abort();
}

node_t* get_expr(code* cd) {
    char filename_svg[WORD_LEN];
    cd->p = 0;
    node_elem_t new_elem;
    node_t* val = get_op(cd);
    while (cd->tkns[cd->p].val.val_op != TREE_NODE_OP_END) {
        node_t* val2 = get_op(cd);
        new_elem.type = TREE_NODE_T_OP;
        new_elem.val.val_op = TREE_NODE_OP_SEMIC;
        val = tree_node_new(&new_elem, val, val2);
        tree_get_graph(filename_svg, val, &(cd->vrs));
    }

    new_elem.type = TREE_NODE_T_OP;
    new_elem.val.val_op = TREE_NODE_OP_END;
    val = tree_node_new(&new_elem, val, NULL);
    tree_get_graph(filename_svg, val, &(cd->vrs));
    
    return val;
}

node_t* get_op(code* cd) {
    node_t* val;
    node_elem_t new_elem;
    if (cd->tkns[cd->p].val.val_op == TREE_NODE_OP_IF) {
        val = get_if(cd);
    } else if (cd->tkns[cd->p].val.val_op == TREE_NODE_OP_WHILE) {
        val = get_while(cd);
    } else if (cd->tkns[cd->p].val.val_op == TREE_NODE_OP_PRINT) {
        val = get_print(cd);
    } else if (cd->tkns[cd->p].val.val_op == TREE_NODE_OP_HLT) {
        new_elem.type = TREE_NODE_T_OP;
        new_elem.val.val_op = TREE_NODE_OP_HLT;
        val = tree_node_new(&new_elem, NULL, NULL);
        cd->p++;
    } else {
        val =  get_approp(cd);
    }

    return val;
}

node_t* get_if(code* cd) {
    node_elem_t new_elem;
    node_t* val3;
    cd->p++;
    if (cd->tkns[cd->p].val.val_op != TREE_NODE_OP_EN_BRACK) syntax_error(__LINE__);
    cd->p++;
    node_t* val = get_comp(cd);
    if (cd->tkns[cd->p].val.val_op != TREE_NODE_OP_CL_BRACK) syntax_error(__LINE__);
    cd->p++;
    if (cd->tkns[cd->p].val.val_op != TREE_NODE_OP_EN_BD) syntax_error(__LINE__);
    cd->p++;
    node_t* val2 = get_op(cd);

    while (cd->tkns[cd->p].val.val_op != TREE_NODE_OP_CL_BD) {
        node_t* val3 = get_op(cd);
        new_elem.type = TREE_NODE_T_OP;
        new_elem.val.val_op = TREE_NODE_OP_SEMIC;
        val2 = tree_node_new(&new_elem, val2, val3);
    }
    
    if (cd->tkns[cd->p].val.val_op != TREE_NODE_OP_CL_BD) syntax_error(__LINE__);
    cd->p++;

    new_elem.type = TREE_NODE_T_OP;
    new_elem.val.val_op = TREE_NODE_OP_IF;

    return tree_node_new(&new_elem, val, val2);
}
  

node_t* get_while(code* cd) {
    node_elem_t new_elem;
    cd->p++;

    if (cd->tkns[cd->p].val.val_op != TREE_NODE_OP_EN_BRACK) syntax_error(__LINE__);
    cd->p++;
    node_t* val = get_comp(cd);
    if (cd->tkns[cd->p].val.val_op != TREE_NODE_OP_CL_BRACK) syntax_error(__LINE__);
    cd->p++;
    node_t* val2 = get_op(cd);

    new_elem.type = TREE_NODE_T_OP;
    new_elem.val.val_op = TREE_NODE_OP_WHILE;

    return tree_node_new(&new_elem, val, val2);

}


node_t* get_print(code* cd) {
    node_t* val = NULL;
    node_elem_t new_elem = {};
    node_t* val2 = NULL;
    cd->p++;

    if (cd->tkns[cd->p].val.val_op != TREE_NODE_OP_EN_BRACK) syntax_error(__LINE__);
    cd->p++;

    val = get_num(cd);

    if (cd->tkns[cd->p].val.val_op != TREE_NODE_OP_CL_BRACK) {
        if (cd->tkns[cd->p].val.val_op != TREE_NODE_OP_COMA) syntax_error(__LINE__);
        cd->p++;

        if (cd->tkns[cd->p].type == TREE_NODE_T_NUM) val2 = get_num(cd);
        else if (cd->tkns[cd->p].type == TREE_NODE_T_VAR) val2 = get_var(cd);
        else syntax_error(__LINE__);

        new_elem.type = TREE_NODE_T_OP;
        new_elem.val.val_op = TREE_NODE_OP_COMA;
        val = tree_node_new(&new_elem, val, val2);
    }

    if (cd->tkns[cd->p].val.val_op != TREE_NODE_OP_CL_BRACK) syntax_error(__LINE__);
    cd->p++;

    new_elem.type = TREE_NODE_T_OP;
    new_elem.val.val_op = TREE_NODE_OP_PRINT;

    if (cd->tkns[cd->p].val.val_op != TREE_NODE_OP_SEMIC) syntax_error(__LINE__);
    cd->p++;

    return tree_node_new(&new_elem, val, NULL);
}


node_t* get_approp(code* cd) {
    node_elem_t new_elem;
    node_t* val = get_var(cd);
    if (cd->tkns[cd->p].val.val_op != TREE_NODE_OP_AP) syntax_error(__LINE__);
    cd->p++;
    node_t* val2 = get_addit(cd);
    if (cd->tkns[cd->p].val.val_op != TREE_NODE_OP_SEMIC) syntax_error(__LINE__);
    cd->p++;
    new_elem.type = TREE_NODE_T_OP;
    new_elem.val.val_op = TREE_NODE_OP_AP;
    
    return tree_node_new(&new_elem, val, val2);
}


node_t* get_comp(code* cd) {
    node_t* val;
    node_elem_t new_elem;
    node_t* val2;
    if (cd->tkns[cd->p].type == TREE_NODE_T_NUM) val = get_num(cd);
    else if (cd->tkns[cd->p].type == TREE_NODE_T_VAR) val = get_var(cd);
    else syntax_error(__LINE__);
    
    if (cd->tkns[cd->p].val.val_op == TREE_NODE_OP_MORE) new_elem.val.val_op = TREE_NODE_OP_MORE;
    else if (cd->tkns[cd->p].val.val_op == TREE_NODE_OP_LESS) new_elem.val.val_op = TREE_NODE_OP_LESS;
    else if (cd->tkns[cd->p].val.val_op == TREE_NODE_OP_EQ) new_elem.val.val_op = TREE_NODE_OP_EQ;
    else if (cd->tkns[cd->p].val.val_op == TREE_NODE_OP_NOT_EQ) new_elem.val.val_op = TREE_NODE_OP_NOT_EQ;
    else syntax_error(__LINE__);
    cd->p++;
    
    new_elem.type = TREE_NODE_T_OP;
    
    if (cd->tkns[cd->p].type == TREE_NODE_T_NUM) val2 = get_num(cd);
    else if (cd->tkns[cd->p].type == TREE_NODE_T_VAR) val2 = get_var(cd);
    else syntax_error(__LINE__);
    
    return tree_node_new(&new_elem, val, val2);
}


node_t* get_addit(code* cd) {
    node_t* val = get_multip(cd);
    node_elem_t new_elem = {};
    while (cd->tkns[cd->p].val.val_op == TREE_NODE_OP_ADD || cd->tkns[cd->p].val.val_op == TREE_NODE_OP_SUB) {
        int op = cd->tkns[cd->p].val.val_op;
        cd->p++;
        node_t* val2 = get_multip(cd);
        new_elem.type = TREE_NODE_T_OP;
        if (op == TREE_NODE_OP_ADD) {
            new_elem.val.val_op = TREE_NODE_OP_ADD;
            //val = val + val2;
        }
        else if (op == TREE_NODE_OP_SUB) {
            new_elem.val.val_op = TREE_NODE_OP_SUB;         
            //val -= val2;
        }
        else syntax_error(__LINE__);
        
        val = tree_node_new(&new_elem, val, val2);
    }

    return val;
}


node_t* get_multip(code* cd) {
    node_t* val = get_pow(cd);
    node_elem_t new_elem;
    while (cd->tkns[cd->p].val.val_op == TREE_NODE_OP_MUL || cd->tkns[cd->p].val.val_op == TREE_NODE_OP_DIV) {
        int op = cd->tkns[cd->p].val.val_op;
        cd->p++;
        node_t* val2 = get_pow(cd);
        new_elem.type = TREE_NODE_T_OP;
        if (op == TREE_NODE_OP_MUL) new_elem.val.val_op = TREE_NODE_OP_MUL;
        else if (op == TREE_NODE_OP_DIV) new_elem.val.val_op = TREE_NODE_OP_DIV;
        else syntax_error(__LINE__);

        val = tree_node_new(&new_elem, val, val2);
    }

    return val;
}

node_t* get_pow(code* cd) {
    node_t* val;
    node_elem_t new_elem;
    node_t* val2;
    val = NULL;

    if (cd->tkns[cd->p].type == TREE_NODE_T_OP && cd->tkns[cd->p].val.val_op == TREE_NODE_OP_EN_BRACK) val = get_brack(cd);
    else if (cd->tkns[cd->p].type == TREE_NODE_T_NUM) val = get_num(cd);
    else if (cd->tkns[cd->p].type == TREE_NODE_T_VAR) val = get_var(cd);

    while (cd->tkns[cd->p].val.val_op == TREE_NODE_OP_POW) {
        cd->p++;

        if (cd->tkns[cd->p].type == TREE_NODE_T_OP && cd->tkns[cd->p].val.val_op == TREE_NODE_OP_EN_BRACK) val = get_brack(cd);
        else if (cd->tkns[cd->p].type == TREE_NODE_T_NUM) val2 = get_num(cd);
        else if (cd->tkns[cd->p].type == TREE_NODE_T_VAR) val2 = get_var(cd);

        new_elem.type = TREE_NODE_T_OP;
        new_elem.val.val_op = TREE_NODE_OP_POW;

        val = tree_node_new(&new_elem, val, val2);
    }
    

    return val;
}


node_t* get_brack(code* cd) {
    node_t* val;
    node_elem_t new_elem;
    node_t* val2;
    if (cd->tkns[cd->p].val.val_op == TREE_NODE_OP_EN_BRACK) {
        cd->p++;
        val = get_addit(cd);
        if (cd->tkns[cd->p].val.val_op != TREE_NODE_OP_CL_BRACK) syntax_error(__LINE__);
        cd->p++;
        return val;
    } 

    return val;
}


node_t* get_num(code* cd) {
    node_elem_t new_node_elem;
    new_node_elem.type = TREE_NODE_T_NUM;
    new_node_elem.val.val_num = cd->tkns[cd->p].val.val_num;
    cd->p++;

    return tree_node_new(&new_node_elem, NULL, NULL);
}


node_t* get_var(code* cd) {
    node_elem_t new_node_elem;
    new_node_elem.type = TREE_NODE_T_VAR;
    var_find_name(&cd->vrs, cd->vrs.vr[cd->tkns[cd->p].val.val_var_id].name, &(new_node_elem.val.val_var_id));
    cd->p++;
    
    return tree_node_new(&new_node_elem, NULL, NULL);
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
                } else if (c == ';' || c == '(' || c == ')' || c == '$' || c == '=' 
                    || c == '+' || c == '-' || c == '*' || c == ':' || c == '^' 
                    || c == '>' || c == '<' || c == ',' || c == '{' || c == '}' 
                    || c == '!' || c == '?') {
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
                    break;
                default:
                    break;
                }
        } 
        if ((isspace(c) || c == EOF) && val[0] != '\0') {
            if (cd->num_elems * sizeof(token_t) == cd->capacity) {
                cd->tkns = (token_t*)realloc(cd->tkns, 2 * cd->capacity);
                if (cd->tkns == NULL) {
                    printf("\nCan't reallocate memory\n");
                    syntax_error(__LINE__);
                }
                cd->capacity = 2 * cd->capacity;
            }
            
            if (tk_type == TREE_NODE_T_VAR || tk_type == TREE_NODE_T_OP) {
                for (int i = 0; i < NUM_INSTR; i++) {
                    if (!strcmp(oprs[i].name, val)) {
                        tk_type = TREE_NODE_T_OP;
                        tk_val = oprs[i].op_num;
                        break;
                    }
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
            cd->num_elems++;
            cd->p++;
            i = 0;
            memset(val, '\0', sizeof(val));
        }
    }

    if (cd->num_elems * sizeof(token_t) == cd->capacity) {
                cd->tkns = (token_t*)realloc(cd->tkns, 2 * cd->capacity);
                if (cd->tkns == NULL) {
                    printf("\nCan't reallocate memory\n");
                    syntax_error(__LINE__);
                }
                cd->capacity = 2 * cd->capacity;
            }
            
    tk_type = TREE_NODE_T_OP;
    tk_val = TREE_NODE_OP_END;
    cd->tkns[cd->p].type = tk_type;
    cd->tkns[cd->p].val.val_op = tk_val;
    cd->num_elems++;
    cd->p++;
    i = 0;
            

    return PARS_MES_OK;
}

PARS_MES code_ctor(code** cd) {
    *cd = (code*)calloc(1, sizeof(code));
    (*cd)->tkns = (token_t*)calloc(1, sizeof(token_t));
    (*cd)->num_elems = 1;
    (*cd)->capacity = sizeof(token_t);
    (*cd)->p = 0;
    (*cd)->vrs = {};

    return PARS_MES_OK;
}

PARS_MES code_dtor(code** cd, node_t** node) {
    node_delete(node);
    (*cd)->p = 0;
    (*cd)->capacity = 0;

    free((*cd)->tkns);
    free((*cd));
    *cd = NULL;

    return PARS_MES_OK;
}

