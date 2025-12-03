#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "equipe.h"
#include "treinador.h" 
#include "pokemon.h"   
#include "utils.h"     

equipe equipes[MAX_EQUIPE];
int equipes_tam = 0;
static int proximo_id_equipe = 1; 


// --- FUNÇÕES CRUD E AUXILIARES ---

// Função para setar o ID inicial através da persistência
void set_proximo_id_equipe(int novo_id){
    proximo_id_equipe = novo_id;
}

// CREATE
int criar_equipe(char* nome, int id_treinador, int ids_instancia[3]){ 
    if(equipes_tam >= MAX_EQUIPE){
        printf("Limite máximo de equipes atingido!\n");
        return 0;
    }
    if (nome == NULL || strlen(nome) == 0) {
        printf("Nome inválido.\n");
        return 0;
    }
    
    // 1. CHECAGEM DE REFERÊNCIA BIDIRECIONAL
    treinador *treinador_ponteiro = obter_treinador(id_treinador);
    
    if (treinador_ponteiro == NULL) {
        printf("ERRO: Treinador ID %d nao encontrado. Criacao de equipe falhou.\n", id_treinador);
        return 0;
    }
    
    // Verifica se o treinador ja possui uma equipe
    if (treinador_ponteiro->id_equipe != 0) {
        printf("ERRO: Treinador %s ja esta associado a outra equipe (ID %d).\n", 
                treinador_ponteiro->nome, treinador_ponteiro->id_equipe);
        return 0;
    }
    
    equipe nova;
    nova.id_equipe = proximo_id_equipe;
    
    // Uso de strncpy com tamanho 50
    strncpy(nova.nome, nome, sizeof(nova.nome) - 1);
    nova.nome[sizeof(nova.nome) - 1] = '\0';
    
    nova.id_treinador = id_treinador;
    
    // CORREÇÃO: Copia o vetor de IDs de Instância fornecido
    memcpy(nova.pokemon_id, ids_instancia, sizeof(nova.pokemon_id)); 
    
    equipes[equipes_tam] = nova;
    
    // 2. ATUALIZAÇÃO BIDIRECIONAL DO TREINADOR
    treinador_ponteiro->id_equipe = nova.id_equipe; // Associa a nova ID da equipe ao Treinador
    
    proximo_id_equipe++;
    equipes_tam++;
    
    printf("Equipe '%s' criada e associada ao treinador %s com sucesso!\n", nova.nome, treinador_ponteiro->nome);
    return 1;
}

// READ ALL
void listar_equipe(){
    if (equipes_tam == 0) {
        printf("Nenhuma equipe cadastrada.\n");
        return;
    }
    
    printf("\n===== LISTA DE EQUIPES =====\n");
    printf("%-5s | %-35s | %-10s\n", "ID", "Nome", "Treinador ID");
    printf("------|-------------------------------------|------------\n");

    for(int i=0; i < equipes_tam; i++){
        treinador *t = obter_treinador(equipes[i].id_treinador);
        const char *nome_treinador = (t != NULL) ? t->nome : "N/A";
        
        printf("%-5d | %-35s | %-10s\n",
            equipes[i].id_equipe,
            equipes[i].nome,
            nome_treinador // Exibe o nome do treinador (melhor UX)
        );
    }
    printf("========================================================\n");
}

// UPDATE
void atualizar_equipe(int id_equipe, int opcao){
    equipe* eq = obter_equipe(id_equipe);
    if(eq == NULL){ 
        printf("Equipe não encontrada!\n");
        return;
    }
    printf("Atualizando Equipe ID %d (%s)...\n", id_equipe, eq->nome);

    // Variável para controle de input de número
    int novo_valor_int;
    char novo_nome[50]; 

    switch(opcao){
        case 1: { // Alterar Nome
            printf("Novo nome (atual: %s): ", eq->nome);
            
            fgets(novo_nome, sizeof(novo_nome), stdin);
            novo_nome[strcspn(novo_nome, "\n")] = '\0';
            
            if (strlen(novo_nome) > 0) {
                strncpy(eq->nome, novo_nome, sizeof(eq->nome) - 1);
                eq->nome[sizeof(eq->nome) - 1] = '\0';
                printf("Nome atualizado com sucesso!\n");
            } else {
                printf("Nome nao pode ser vazio. Atualizacao cancelada.\n");
            }
            break;
        }
        case 2: { // Alterar ID do Treinador (Com lógica bidirecional)
            printf("Novo ID do treinador (atual: %d): ", eq->id_treinador);
            
            listar_treinador(); 

            if (scanf("%d", &novo_valor_int) == 1 && novo_valor_int >= 0) {
                limpar_buffer();
                treinador *novo_t = obter_treinador(novo_valor_int);

                if (novo_t == NULL) {
                    printf("ERRO: Novo Treinador ID %d nao encontrado.\n", novo_valor_int);
                } else if (novo_t->id_equipe != 0 && novo_t->id_equipe != eq->id_equipe) {
                    printf("ERRO: Treinador %s ja possui outra equipe (ID %d).\n", novo_t->nome, novo_t->id_equipe);
                } else {
                    // 1. Limpa a referencia na struct Treinador Antiga
                    if (eq->id_treinador != 0) {
                        treinador *antigo_t = obter_treinador(eq->id_treinador);
                        if (antigo_t != NULL) {
                            antigo_t->id_equipe = 0;
                        }
                    }
                    
                    // 2. Associa a nova referencia
                    eq->id_treinador = novo_valor_int;
                    novo_t->id_equipe = eq->id_equipe;
                    printf("ID do Treinador atualizado para %s com sucesso!\n", novo_t->nome);
                }
            } else {
                printf("Entrada invalida ou ID negativo. Atualizacao cancelada.\n");
                limpar_buffer();
            }
            break;
        }
        case 3: { // Gerenciar Pokémons (Implementação simples)
            printf("Gerenciamento de Pokemons: Lógica ainda a ser implementada no menu de edição.\n");
            break;
        }
        default:
            printf("Opcao invalida! Nenhuma alteracao realizada.\n");
    }
}

// DELETE
int deletar_equipe(int id_equipe){
    for(int i=0; i < equipes_tam; i++){
        if(equipes[i].id_equipe == id_equipe){
            
            // ADIÇÃO: LIMPAR REFERÊNCIA NO TREINADOR
            if (equipes[i].id_treinador != 0) {
                treinador *t = obter_treinador(equipes[i].id_treinador);
                if (t != NULL) {
                    t->id_equipe = 0; // Desassocia a equipe do Treinador
                }
            }
            
            // Usa lógica de Deslocamento (Shifting)
            for (int j = i; j < equipes_tam - 1; j++) {
                equipes[j] = equipes[j + 1];
            }
            equipes_tam--;
            printf("Equipe ID %d deletada com sucesso.\n", id_equipe);
            return 1;
        }
    }
    printf("ERRO: Equipe ID %d não encontrada.\n", id_equipe);
    return 0;
}

// AUXILIAR: Obter Ponteiro
equipe* obter_equipe(int id_equipe){
    for(int i=0; i < equipes_tam; i++){
        if(equipes[i].id_equipe == id_equipe){
            return &equipes[i];
        }
    }
    return NULL;
}

// AUXILIAR: Exibir Detalhes
void exibir_equipe(int id_equipe){
    equipe* eq = obter_equipe(id_equipe);
    if(eq == NULL){
        printf("Equipe não encontrada!\n");
        return;
    }

    printf("\n===== DADOS DA EQUIPE =====\n");
    printf("ID: %d\n", eq->id_equipe);
    printf("Nome: %s\n", eq->nome);
    printf("ID Treinador: %d\n", eq->id_treinador);
    
    // Exibe a lista de Pokémons (por ID de Instância)
    printf("Pokémons (IDs de Instância): ");
    for(int i = 0; i < 3; i++) {
        int id_pkm = eq->pokemon_id[i];
        if (id_pkm != 0) {
            pokemon *pkm = obter_pokemon(id_pkm);
            if (pkm != NULL) {
                pokedex *molde = obter_pokedex(pkm->id_pokedex);
                const char *nome_pkm = (molde != NULL) ? molde->nome : "N/A";
                printf("Slot %d: %s (ID Instância: %d) ", i + 1, nome_pkm, id_pkm); 
            } else {
                printf("Slot %d: ID %d (Inválido) ", i + 1, id_pkm); 
            }
        } else {
            printf("Slot %d: Vazio ", i + 1);
        }
        if (i < 2) printf("| ");
    }
    printf("\n=============================\n");
}
