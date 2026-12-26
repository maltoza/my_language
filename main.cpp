#include <stdio.h>
#include "./parser/parser.h"
#include "./assembly/assembly.h"
#include "./processor/proc/proc.h"
#include "./processor/compilator/compilator.h"

int main(void) {
    system("del /Q Graphviz\\*.gv");
    system("del /Q Graphviz\\*.svg");

    printf("\n\n\n");  
    asm_t* asmb;
    code* cd;
    processor proc1;
    FILE* file_r = fopen("expr.txt", "r");
    char file_w[50] = "./processor/tests_asm/sq.asm";
    char file_bin[50] = "./processor/code.bin";

    if (file_r == NULL) syntax_error(__LINE__);
    code_ctor(&cd);
    asm_ctor(&asmb);

    rd_tokens(file_r, cd);

    node_t* res = get_expr(cd);

    write_file(cd, asmb, res, file_w);
    fclose(file_r);
    
    comp(file_w, file_bin);

    // инициализация процессора
    PROC_ERROR result = proc_ctor(&proc1);
    if (result != PROC_OK) {
        RETURN_ERROR(result);
    } 

    // считать данные из .bin файла
    result = proc_load(&proc1, file_bin);
    if (result != PROC_OK) {
        RETURN_ERROR(result);
    } 

    // работа программы
    result = proc_run(&proc1);
    if (result != PROC_HLT && result != PROC_OK) {
        RETURN_ERROR(result);
    } 

    code_dtor(&cd, &res);

    getchar();
    return 0;
}
