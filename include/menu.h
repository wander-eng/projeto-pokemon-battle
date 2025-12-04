//menu.h
#ifndef MENU_H
#define MENU_H
#include "utils.h"

//FUNÇÃO MENU PRINCIPAL
void menu_principal(); //imprime o menu principal em tela

//[OPÇÃO 1]: Batalha
void menu_batalha();
void menu_iniciar_batalha();
void menu_historico_batalha();
void menu_historico_batalha_esp();

//[OPÇÃO 2] FUNÇÕES MENU POKEDEX:
void menu_pokedex(); //opção 2 do menu principal
void menu_criar_pokedex();//CREATE
void menu_listar_pokedex();//READ
void menu_atualizar_pokedex();//UPDATE
void menu_deletar_pokedex();//DELETE

//[OPÇÃO 3] MENU GERENCIAR EQUIPE:
void menu_equipe();//opção 3 do menu principal
void menu_criar_equipe();//3.1 CREATE equipe
void menu_listar_equipe();//3.2 READ equipe
void menu_atualizar_equipe(); //3.3: Atualizar equipe ou menu de gerenciamento de pokemons
void menu_deletar_equipe(); //3.4 DELETE equipe

//[OPÇÃO 3.3.1] FUNÇÕES MENU POKEMON:
void menu_pokemon(int id_equipe_pai); //3.3.1: Menu gerenciar pokemons
void menu_listar_pokemon_esp(int id_equipe_pai);//3.3.1.2: READ pokemon. Mostra os pokemons de uma dada equipe.
void menu_listar_pokemon();//lista todos os pokemons cadastrados
void menu_deletar_pokemon(int id_equipe_pai);//3.3.1.4: DELETE pokemon. Remove pokemon da equipe 

//[OPÇÃO 4] MENU TREINADOR
void menu_treinador(); //opção 4 do menu principal
void menu_criar_treinador();//4.1 CREATE treinadores
void menu_listar_treinador();//4.2 READ treinadores
void menu_atualizar_treinador();//4.3 UPDATE treinadores
void menu_deletar_treinador();//4.4 DELETAR treinadores

//[OPÇÃO 5]FUNÇÕES MENU AÇÃO:
void menu_acao(); //opção 5 do menu principal
void menu_criar_acao();
void menu_listar_acao();
void menu_atualizar_acao();
void menu_deletar_acao();

//[OPÇÃO 6]FUNÇÕES ESTATISTICA:
void menu_estatistica();
void exibir_estatistica(); 
void limpar_estatistica();

//[OPÇÃO 7]RANKING:
void menu_ranking();
void exibir_ranking(); 
void limpar_ranking();

#endif
