#ifndef POKEMON_H
#define POKEMON_H
#define MAX_POKEMON 900 // Limite de Pokémons de Instância no jogo (3 por equipe * 300 equipes)
#include "utils.h"

typedef struct {
int id_pokemon;//id do pokemon em si, usado na struct "Equipe"
int id_pokedex;//id do pokemon na base de dados (Pokedex)
int hp_atual; //hp da cópia do pokemon, usado na batalha
int sp_atual; //sp da cópia do pokemon, usado na batalha
int vivo; //1=ainda vivo 0= desmaiou
} pokemon;
extern pokemon pokemon_catalogo[MAX_POKEMON];
extern int pokemon_tam;

// FUNÇÕES CRUD

int criar_pokemon(int id_pokedex_template);// recebe o id de uma espécie da Pokedex, clona ela e cria uma instância (retorna o ID da instância ou 0 em falha)
void listar_pokemons(); //lista pokemons cadastrados.
int deletar_pokemon(int id_pokemon); // Remove instância do catálogo

// FUNÇÕES AUXILIARES
pokemon* obter_pokemon(int id_pokemon);
void set_proximo_id_pokemon(int novo_id);

#endif
