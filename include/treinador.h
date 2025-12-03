#ifndef TREINADOR_H
#define TREINADOR_H
#define MAX_TREINADOR 300
#include "utils.h"

typedef struct treinador {
    int id_treinador;
    char nome[50]; // Nome do treinador (50 caracteres)
    int pontos;     
    int id_equipe;  // ID da equipe ativa
} treinador;

extern treinador treinadores[MAX_TREINADOR];
extern int treinadores_tam;

// FUNÇÕES CRUD
int criar_treinador(char* nome);
void listar_treinador();
void atualizar_treinador(int id_treinador, int opcao);
int deletar_treinador(int id_treinador);

// FUNÇÕES AUXILIARES
treinador* obter_treinador(int id_treinador);
void exibir_treinador(int id_treinador);
void set_proximo_id_treinador(int novo_id);

#endif
