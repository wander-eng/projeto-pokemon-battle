#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/equipe.h"

equipe equipes[MAX_EQUIPE];
int equipes_tam = 0;
int proximo_id_equipe = 1;

// Função para setar o ID inicial através da persistência
void set_proximo_id_equipe(int novo_id){
    proximo_id_equipe = novo_id;
}

int criar_equipe(char* nome, int id_treinador){
    if(equipes_tam >= MAX_EQUIPE){
        printf("Limite máximo de equipes atingido!\n");
        return 0;
    }

    equipe nova;
    nova.id_equipe = proximo_id_equipe++;
    strcpy(nova.nome, nome);
    nova.id_treinador = id_treinador;

    equipes[equipes_tam++] = nova;
    return 1;
}

void listar_equipe(){
    printf("\n===== LISTA DE EQUIPES =====\n");
    for(int i=0; i < equipes_tam; i++){
        printf("ID: %d | Nome: %s | Treinador: %d\n",
            equipes[i].id_equipe,
            equipes[i].nome,
            equipes[i].id_treinador
        );
    }
}

void atualizar_equipe(int id_equipe, int opcao){
    equipe* eq = obter_equipe(id_equipe);
    if(!eq){
        printf("Equipe não encontrada!\n");
        return;
    }

    switch(opcao){
        case 1: {
            char novo_nome[30];
            printf("Novo nome: ");
            scanf("%s", novo_nome);
            strcpy(eq->nome, novo_nome);
            break;
        }
        case 2: {
            int novo_treinador;
            printf("Novo ID do treinador: ");
            scanf("%d", &novo_treinador);
            eq->id_treinador = novo_treinador;
            break;
        }
        default:
            printf("Opcao invalida!\n");
    }
}

int deletar_equipe(int id_equipe){
    for(int i=0; i < equipes_tam; i++){
        if(equipes[i].id_equipe == id_equipe){
            equipes[i] = equipes[equipes_tam - 1];
            equipes_tam--;
            return 1;
        }
    }
    return 0;
}

equipe* obter_equipe(int id_equipe){
    for(int i=0; i < equipes_tam; i++){
        if(equipes[i].id_equipe == id_equipe){
            return &equipes[i];
        }
    }
    return NULL;
}

void exibir_equipe(int id_equipe){
    equipe* eq = obter_equipe(id_equipe);
    if(!eq){
        printf("Equipe não encontrada!\n");
        return;
    }

    printf("\n===== DADOS DA EQUIPE =====\n");
    printf("ID: %d\n", eq->id_equipe);
    printf("Nome: %s\n", eq->nome);
    printf("Treinador: %d\n", eq->id_treinador);
}

