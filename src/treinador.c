#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/treinador.h"

treinador treinadores[MAX_TREINADOR];
int treinadores_tam = 0;
int proximo_id_treinador = 1;

void set_proximo_id_treinador(int novo_id){
    proximo_id_treinador = novo_id;
}

int criar_treinador(char* nome, int nivel){
    if(treinadores_tam >= MAX_TREINADOR){
        printf("Limite máximo de treinadores atingido!\n");
        return 0;
    }

    treinador novo;
    novo.id_treinador = proximo_id_treinador++;
    strcpy(novo.nome, nome);
    novo.nivel = nivel;

    treinadores[treinadores_tam++] = novo;
    return 1;
}

void listar_treinador(){
    printf("\n===== LISTA DE TREINADORES =====\n");
    for(int i=0; i < treinadores_tam; i++){
        printf("ID: %d | Nome: %s | Nivel: %d\n",
            treinadores[i].id_treinador,
            treinadores[i].nome,
            treinadores[i].nivel
        );
    }
}

void atualizar_treinador(int id_treinador, int opcao){
    treinador* t = obter_treinador(id_treinador);
    if(!t){
        printf("Treinador nao encontrado!\n");
        return;
    }

    switch(opcao){
        case 1: {
            char novo_nome[30];
            printf("Novo nome: ");
            scanf("%s", novo_nome);
            strcpy(t->nome, novo_nome);
            break;
        }
        case 2: {
            int novo_nivel;
            printf("Novo nivel: ");
            scanf("%d", &novo_nivel);
            t->nivel = novo_nivel;
            break;
        }
        default:
            printf("Opcao invalida!\n");
    }
}

int deletar_treinador(int id_treinador){
    for(int i=0; i < treinadores_tam; i++){
        if(treinadores[i].id_treinador == id_treinador){
            treinadores[i] = treinadores[treinadores_tam - 1];
            treinadores_tam--;
            return 1;
        }
    }
    return 0;
}

treinador* obter_treinador(int id_treinador){
    for(int i=0; i < treinadores_tam; i++){
        if(treinadores[i].id_treinador == id_treinador){
            return &treinadores[i];
        }
    }
    return NULL;
}

void exibir_treinador(int id_treinador){
    treinador* t = obter_treinador(id_treinador);

    if(!t){
        printf("Treinador nao encontrado!\n");
        return;
    }

    printf("\n===== DADOS DO TREINADOR =====\n");
    printf("ID: %d\n", t->id_treinador);
    printf("Nome: %s\n", t->nome);
    printf("Nivel: %d\n", t->nivel);
}
