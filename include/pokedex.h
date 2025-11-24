//pokedex.h
#ifndef POKEDEX_H
#define POKEDEX_H
#define MAX_POKEDEX 500
#include "utils.h"

typedef struct {
    int id_pokedex; //id do pokedex (template de pokemon)
    char nome[30]; //nome do pokemon
    int hp_base; //hp = vida
    int sp_base; //sp = estamina
    int atk_base; //atk = modificador de ataque
    int def_base; //def = modificador de defesa
    int vel_base; // define quem age primeiro
    int acao_id[4]; //vetor de ações, sendo que a ação de descanso é comum a todos
} pokedex;

// avisando que existe a Variável Global no código fonte (acao.c)
extern pokedex pokedex_catalogo[MAX_POKEDEX];
extern int pokedex_tam;

//FUNÇÕES CRUD:
int criar_pokedex(char* nome, int hp_base, int sp_base, int atk_base, int def_base, int vel_base, int acao_id[4]);                    // Adiciona nova especie ao jogo
void listar_pokedex();                                  // Exibe todos os pokemons cadastrados na pokedex
void atualizar_pokedex(int id_pokedex,int opcao);        // Atualiza dados de uma especie
int deletar_pokedex(int id_pokedex);                       // Remove especie do jogo | Retorna: 1=sucesso, 0=não encontrado
//FUNÇÕES AUXILIARES:
pokedex* obter_pokedex(int id_pokedex);						//Obter um endereço de uma especie pelo seu id
void exibir_pokedex(int id_podedex); 						//Exibir detalhes da especie (recebe id e exibe detalhes da especie associada a esse id)
void set_proximo_id_pokedex(int novo_id);					//Função para trazer o próximo id usando o arquivo de persistência (importante tbm para criar_pokedex())

#endif
