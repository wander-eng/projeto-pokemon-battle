#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "treinador.h"
#include "utils.h" // Para limpar_buffer, pausar, etc.

// Variáveis de Controle
treinador treinadores[MAX_TREINADOR];
int treinadores_tam = 0;
static int proximo_id_treinador = 1; // Usando static para segurança


void set_proximo_id_treinador(int novo_id){
    proximo_id_treinador = novo_id;
}

// CREATE
// ?? CORREÇÃO: Função criar_treinador agora só recebe o nome
int criar_treinador(char* nome){ 
    if(treinadores_tam >= MAX_TREINADOR){
        printf("Limite máximo de treinadores atingido!\n");
        return 0;
    }
    if (nome == NULL || strlen(nome) == 0) {
        printf("Nome inválido.\n");
        return 0;
    }
    // ?? REMOVIDA: Checagem de pontos negativos, pois não é mais um parâmetro de entrada.

    treinador novo;
    novo.id_treinador = proximo_id_treinador;
    
    strncpy(novo.nome, nome, sizeof(novo.nome) - 1);
    novo.nome[sizeof(novo.nome) - 1] = '\0';
    
    novo.pontos = 0; // ?? CORREÇÃO: O novo treinador SEMPRE começa com 0 pontos
    novo.id_equipe = 0;   // Valor inicial: nenhuma equipe associada
    
    treinadores[treinadores_tam] = novo;
    proximo_id_treinador++;
    treinadores_tam++;
    
    printf("Treinador '%s' criado com sucesso!\n", novo.nome);
    return 1;
}

// READ ALL
void listar_treinador(){
    if (treinadores_tam == 0) {
        printf("Nenhum treinador cadastrado.\n");
        return;
    }
    
    printf("\n===== LISTA DE TREINADORES =====\n");
    printf("%-5s | %-35s | %-8s | %-8s\n", "ID", "Nome", "Pontos", "Equipe ID");
    printf("------|-------------------------------------|----------|----------\n");
    
    for(int i=0; i < treinadores_tam; i++){
        printf("%-5d | %-35s | %-8d | %-8d\n",
            treinadores[i].id_treinador,
            treinadores[i].nome,
            treinadores[i].pontos, 
            treinadores[i].id_equipe 
        );
    }
    printf("==============================================================\n");
}

// UPDATE
void atualizar_treinador(int id_treinador, int opcao){
    treinador* t = obter_treinador(id_treinador);
    if(t == NULL){ 
        printf("Treinador nao encontrado!\n");
        return;
    }
    printf("Atualizando Treinador ID %d (%s)...\n", id_treinador, t->nome);

    switch(opcao){
        case 1: { // Alterar Nome
            char novo_nome[50]; 
            printf("Novo nome (atual: %s): ", t->nome);
            
            fgets(novo_nome, sizeof(novo_nome), stdin);
            novo_nome[strcspn(novo_nome, "\n")] = '\0';
            
            if (strlen(novo_nome) > 0) {
                strncpy(t->nome, novo_nome, sizeof(t->nome) - 1);
                t->nome[sizeof(t->nome) - 1] = '\0';
                printf("Nome atualizado com sucesso!\n");
            } else {
                printf("Nome nao pode ser vazio. Atualizacao cancelada.\n");
            }
            break;
        }
        case 2: { // Alterar Pontos
            int novo_pontos;
            printf("Novos pontos (atuais: %d): ", t->pontos);
            
            if (scanf("%d", &novo_pontos) == 1 && novo_pontos >= 0) {
                t->pontos = novo_pontos;
                printf("Pontos atualizados com sucesso!\n");
            } else {
                printf("Entrada invalida ou valor negativo. Atualizacao cancelada.\n");
            }
            limpar_buffer();
            break;
        }
        case 3: { // Alterar ID da Equipe
            int novo_id_equipe;
            printf("Novo ID de Equipe (atual: %d): ", t->id_equipe);
            
            if (scanf("%d", &novo_id_equipe) == 1 && novo_id_equipe >= 0) {
                t->id_equipe = novo_id_equipe;
                printf("ID da Equipe atualizado com sucesso!\n");
            } else {
                printf("Entrada invalida ou valor negativo. Atualizacao cancelada.\n");
            }
            limpar_buffer();
            break;
        }
        default:
            printf("Opcao invalida! Nenhuma alteracao realizada.\n");
    }
}

// DELETE
int deletar_treinador(int id_treinador){
    for(int i=0; i < treinadores_tam; i++){
        if(treinadores[i].id_treinador == id_treinador){
            // Usa lógica de Deslocamento (Shifting)
            for (int j = i; j < treinadores_tam - 1; j++) {
                treinadores[j] = treinadores[j + 1];
            }
            treinadores_tam--;
            printf("Treinador ID %d deletado com sucesso.\n", id_treinador);
            return 1;
        }
    }
    printf("ERRO: Treinador ID %d não encontrado.\n", id_treinador);
    return 0;
}

// AUXILIAR: Obter Ponteiro
treinador* obter_treinador(int id_treinador){
    for(int i=0; i < treinadores_tam; i++){
        if(treinadores[i].id_treinador == id_treinador){
            return &treinadores[i];
        }
    }
    return NULL;
}

// AUXILIAR: Exibir Detalhes
void exibir_treinador(int id_treinador){
    treinador* t = obter_treinador(id_treinador);

    if(t == NULL){
        printf("Treinador nao encontrado!\n");
        return;
    }

    printf("\n===== DADOS DO TREINADOR =====\n");
    printf("ID: %d\n", t->id_treinador);
    printf("Nome: %s\n", t->nome);
    printf("Pontos: %d\n", t->pontos);
    printf("ID Equipe Ativa: %d\n", t->id_equipe);
}
