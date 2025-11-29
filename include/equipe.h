#ifndef EQUIPE_H
#define EQUIPE_H
#define MAX_EQUIPE 100

#include "utils.h"

// Estrutura da Equipe (modelo base)
typedef struct equipe {
    int id_equipe;
    char nome[30];
    int id_treinador;   // ID do treinador associado
    // TODO: adicionar lista de Pokémon quando a estrutura estiver definida
} equipe;

// Variáveis globais (implementadas em equipe.c)
extern equipe equipes[MAX_EQUIPE];
extern int equipes_tam;

// FUNÇÕES CRUD
int criar_equipe(char* nome, int id_treinador);
void listar_equipe();
void atualizar_equipe(int id_equipe, int opcao);
int deletar_equipe(int id_equipe);

// FUNÇÕES AUXILIARES
equipe* obter_equipe(int id_equipe);
void exibir_equipe(int id_equipe);
void set_proximo_id_equipe(int novo_id);

#endif

