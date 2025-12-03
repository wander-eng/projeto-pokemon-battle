#ifndef EQUIPE_H
#define EQUIPE_H
#define MAX_EQUIPE 300

#include "utils.h"

typedef struct equipe {
    int id_equipe;
    char nome[50];
    int pokemon_id[3]; // IDs dos Pokémons de Instância (Clones)
    int id_treinador;   // ID do treinador associado
} equipe;

// Variáveis globais (implementadas em equipe.c)
extern equipe equipes[MAX_EQUIPE];
extern int equipes_tam;

// FUNÇÕES CRUD
int criar_equipe(char* nome, int id_treinador, int ids_instancia[3]); 
void listar_equipe();
void atualizar_equipe(int id_equipe, int opcao);
int deletar_equipe(int id_equipe);              

// FUNÇÕES AUXILIARES
equipe* obter_equipe(int id_equipe);           
void exibir_equipe(int id_equipe);             
void set_proximo_id_equipe(int novo_id);         

#endif
