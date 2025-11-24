//utils.c
#include <stdio.h>
#include <stdlib.h>
#include "utils.h"


void exibir_erro(const char* mensagem) {
    printf(TXT_VERMELHO "ERRO: %s" ESTILO_RESET "\n", mensagem);
}

void exibir_sucesso(const char* mensagem) {
    printf(TXT_VERDE  " %s" ESTILO_RESET "\n", mensagem);
}

void exibir_aviso(const char* mensagem) {
    printf(TXT_AMARELO "%s" ESTILO_RESET "\n", mensagem);
}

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

