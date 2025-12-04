#ifndef EQUIPE_H
#define EQUIPE_H

#define MAX_EQUIPE 300
#include "utils.h"

typedef struct equipe {
    int id_equipe;
    char nome[50];
    int pokemon_id[3];
    int id_treinador;
} equipe;

extern equipe equipes[MAX_EQUIPE];
extern int equipes_tam;

int criar_equipe(char* nome, int id_treinador, int ids_instancia[3]);
void listar_equipe();
void atualizar_equipe(int id_equipe, int opcao);
int deletar_equipe(int id_equipe);

equipe* obter_equipe(int id_equipe);
void exibir_equipe(int id_equipe);
void set_proximo_id_equipe(int novo_id);

#endif
