#include <stdio.h>
#include "./parser/parser.h"

int main(void) {
    system("del /Q Graphviz\\*.gv");
    system("del /Q Graphviz\\*.svg");

    printf("\n\n\n");  
    code* cd;
    FILE* file = fopen("expr.txt", "r");
    if (file == NULL) syntax_error(__LINE__);
    code_ctor(&cd);

    rd_tokens(file, cd);

    // for (int i = 0; i < cd->p; i++) {
    //     printf("%d %d\n", cd->tkns[i].type, cd->tkns[i].val.val_num);
    // }
    
    node_t* res = get_expr(cd);

    code_dtor(&cd, &res);


    return 0;
}
