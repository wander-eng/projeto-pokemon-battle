//utils.h
#ifndef UTILS_H
#define UTILS_H
#include <stdio.h>

// Estilos
#define ESTILO_RESET   "\x1b[0m"
#define ESTILO_NEGRITO "\x1b[1m"
#define ESTILO_SUBLINHADO "\x1b[4m"

// Texto
#define TXT_VERMELHO "\x1b[31m"
#define TXT_VERDE    "\x1b[32m"
#define TXT_AMARELO  "\x1b[33m"
#define TXT_AZUL     "\x1b[34m"
#define TXT_BRANCO_F "\x1b[97m" 

// Fundo
#define BG_VERMELHO "\x1b[41m"
#define BG_AZUL     "\x1b[44m"
#define BG_PRETO    "\x1b[40m"

void exibir_erro(const char* mensagem);//Colocar mensagem entre aspas. Imprime na cor vermelha.
void exibir_sucesso(const char* mensagem);//Colocar mensagem entre aspas. Imprime na cor verde.
void exibir_aviso(const char* mensagem); //Colocar mensagem entre aspas. Imprime na cor amarela.

void limpar_tela();              // Limpa a tela
void pausar();                    // Aguarda ENTER
void limpar_buffer();              //limpa o buffer, tirando /n da memória. Usar sempre depois de ler número e antes de fgets().

#endif
