#include <assert.h>
#include "parser.h"

#define NUM_LEN 50

// TODO RETURN_ERROR() print_error() через свитч сделать вывод ошибок (вместо syntax error)

const char* s = NULL;
int p = 0;
vars_t vrs;

int syntax_error(int line) {
    printf("Syntax Error in line %d", line);
    abort();
}


node_t* get_expr(const char* str) {
    s = str;
    char filename_svg[WORD_LEN];
    p = 0;
    node_t* val;
    while (s[p] != '$') {
        val = get_approp();
        tree_get_graph(filename_svg, val, &vrs);
        if (s[p] != ';') syntax_error(__LINE__);
        p++;
    }
    
    return val;
}

node_t* get_approp(void) {
    node_elem_t new_elem;
    node_t* val = get_var();
    if (s[p] != '=') syntax_error(__LINE__);
    p++;
    node_t* val2 = get_addit();
    new_elem.type = TREE_NODE_T_OP;
    new_elem.val.val_op = TREE_NODE_OP_EQ;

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

int main(void) {
    system("del /Q Graphviz\\*.gv");
    system("del /Q Graphviz\\*.svg");

    node_t* res = get_expr("ab=3;cd0=45+35;$");

    return 0;
}


