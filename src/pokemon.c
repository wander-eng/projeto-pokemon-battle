#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pokemon.h"
#include "pokedex.h" 
#include "utils.h"

// Variáveis Globais do Módulo
pokemon pokemon_catalogo[MAX_POKEMON];
int pokemon_tam = 0; 
static int proximo_id_pokemon = 1;

// Retorna o ID da nova instância criada ou 0 se falhou
int criar_pokemon(int id_pokedex_template) {
    if (pokemon_tam >= MAX_POKEMON) {
        printf("ERRO: Limite máximo de instâncias de Pokémon atingido.\n");
        return 0;
    }
    
    // 1. Obter o MOLDE (Template) da Pokedex
    pokedex *molde = obter_pokedex(id_pokedex_template);
    
    if (molde == NULL) {
        printf("ERRO: Molde Pokedex ID %d não encontrado. Clonagem falhou.\n", id_pokedex_template);
        return 0;
    }

    // 2. Criar a nova Instância (Clone)
    pokemon novo_pkm;
    
    novo_pkm.id_pokemon = proximo_id_pokemon;
    novo_pkm.id_pokedex = molde->id_pokedex;
    
    // 3. CLONAGEM DO ESTADO INICIAL (HP e SP base do molde -> HP e SP atual da instância)
    novo_pkm.hp_atual = molde->hp_base;
    novo_pkm.sp_atual = molde->sp_base;
    novo_pkm.vivo = 1; // Sempre começa vivo
    
    // 4. Armazenar no Catálogo Global
    pokemon_catalogo[pokemon_tam] = novo_pkm;
    
    proximo_id_pokemon++;
    pokemon_tam++;
    
    printf("Instância de %s (ID %d) clonada com sucesso!\n", molde->nome, novo_pkm.id_pokemon);
    return novo_pkm.id_pokemon;
}

// FUNÇÃO LISTAR POKEMON (READ)
void listar_pokemons() {
    if (pokemon_tam == 0) {
        printf("Nenhuma instância de Pokémon criada.\n");
        return;
    }

    printf("\n========= CATÁLOGO DE INSTÂNCIAS (POKÉMON) =========\n");
    printf("%-5s | %-10s | %-15s | %-8s | %-8s | %-8s\n", 
           "ID", "Template ID", "Espécie", "HP Atual", "SP Atual", "Status");
    printf("------|------------|-----------------|----------|----------|----------\n");

    for (int i = 0; i < pokemon_tam; i++) {
        pokemon *pkm = &pokemon_catalogo[i];
        pokedex *molde = obter_pokedex(pkm->id_pokedex);
        
        const char *nome_especie = (molde != NULL) ? molde->nome : "ERRO MOLDE";
        const char *status_str = (pkm->vivo == 1) ? "ATIVO" : "NOCAUTE";

        printf("%-5d | %-10d | %-15s | %-8d | %-8d | %-8s\n", 
               pkm->id_pokemon, 
               pkm->id_pokedex,
               nome_especie,
               pkm->hp_atual,
               pkm->sp_atual,
               status_str);
    }
    printf("====================================================\n");
}

// FUNÇÃO DELETAR POKEMON (DELETE)
// Remove uma instância do catálogo de Pokémons.
int deletar_pokemon(int id_pokemon) {
    for (int i = 0; i < pokemon_tam; i++) {
        if (pokemon_catalogo[i].id_pokemon == id_pokemon) {
            
            // Lógica de deslocamento (shifting)
            for (int j = i; j < pokemon_tam - 1; j++) {
                pokemon_catalogo[j] = pokemon_catalogo[j + 1];
            }
            
            pokemon_tam--;
            printf("Instância de Pokémon ID %d deletada com sucesso.\n", id_pokemon);
            return 1;
        }
    }
    printf("ERRO: Instância de Pokémon ID %d não encontrada.\n", id_pokemon);
    return 0;
}

// FUNÇÃO AUXILIAR: Obtém o ponteiro de uma instância
pokemon* obter_pokemon(int id_pokemon) {
    for (int i = 0; i < pokemon_tam; i++) {
        if (pokemon_catalogo[i].id_pokemon == id_pokemon) {
            return &pokemon_catalogo[i];
        }
    }
    return NULL;
}

// FUNÇÃO AUXILIAR: Define o próximo ID (para persistência)
void set_proximo_id_pokemon(int novo_id) {
    proximo_id_pokemon = novo_id;
}
