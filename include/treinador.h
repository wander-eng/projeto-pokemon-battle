#ifndef TREINADOR_H
#define TREINADOR_H
#define MAX_TREINADOR 100

#include "utils.h"

typedef struct treinador {
    int id_treinador;
    char nome[30];
    int nivel;
    // TODO: vincular equipe depois
} treinador;

// Variáveis globais
extern treinador treinadores[MAX_TREINADOR];
extern int treinadores_tam;

// FUNÇÕES CRUD
int criar_treinador(char* nome, int nivel);
void listar_treinador();
void atualizar_treinador(int id_treinador, int opcao);
int deletar_treinador(int id_treinador);

// FUNÇÕES AUXILIARES
treinador* obter_treinador(int id_treinador);
void exibir_treinador(int id_treinador);
void set_proximo_id_treinador(int novo_id);

#endif
