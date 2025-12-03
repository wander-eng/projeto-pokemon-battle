//utils.c
#include <stdio.h>
#include <stdlib.h>
#include "utils.h"


void limpar_tela() {
    printf("\x1b[2J\x1b[H");
    fflush(stdout);
    //system("cls");
}

void pausar() {
    printf("\nPressione ENTER para continuar...");
    getchar();
}

void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

