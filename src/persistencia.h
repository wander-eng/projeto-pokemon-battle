//persistencia.h
#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H
#include "utils.h"

//FUNÇÕES DE PERSISTENCIA
//Funções gerais para main.c
void salvar_tudo();
void carregar_tudo();
//módulo pokedex.c
void salvar_pokedex(const char *caminho);
void carregar_pokedex(const char *caminho);
//módulo pokemon.c
void salvar_pokemon(const char *caminho);
void carregar_pokemon(const char *caminho);
//módulo acao.c
void salvar_acao(const char *caminho);
void carregar_acao(const char *caminho);
//módulo equipe.c
void salvar_equipe(const char *caminho);
void carregar_equipe(const char *caminho);
//módulo treinador.c
void salvar_treinador(const char *caminho);
void carregar_treinador(const char *caminho);
//módulo batalha.c
void salvar_batalha(const char *caminho);
void carregar_batalha(const char *caminho);
//módulo turno.c
void salvar_turno(const char *caminho);
void carregar_turno(const char *caminho);
//módulo resultado.c
void salvar_resultado(const char *caminho);
void carregar_resultado(const char *caminho);
//módulo estatistica.c
void salvar_estatistica(const char *caminho);
void carregar_estatistica(const char *caminho);
//módulo ranking.c
void salvar_ranking(const char *caminho);
void carregar_ranking(const char *caminho);
#endif
