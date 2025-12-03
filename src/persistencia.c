//persistencia.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "persistencia.h"
#include "menu.h"
#include "pokedex.h"
#include "pokemon.h"
#include "acao.h"
#include "equipe.h"
#include "treinador.h"
#include "batalha.h"
#include "turno.h"
#include "resultado.h"
#include "estatistica.h"
#include "ranking.h"

//PERSISTENCIA GERAL (chama as funções de salvar e carregar na main)
void carregar_tudo(){
	carregar_pokedex("dados/pokedex.txt");
	carregar_pokemon("dados/pokemon.txt");
	carregar_acao("dados/acao.txt");
	carregar_treinador("dados/treinador.txt");
	carregar_equipe("dados/equipe.txt");
	carregar_batalha("dados/batalha.txt");
	carregar_turno("dados/turno.txt");
	carregar_resultado("dados/resultado.txt");
	carregar_estatistica("dados/estatistica.txt");
	carregar_ranking("dados/ranking.txt");
	pausar();
}
void salvar_tudo(){
	salvar_pokedex("dados/pokedex.txt");
	salvar_pokemon("dados/pokemon.txt");
	salvar_acao("dados/acao.txt");
	salvar_treinador("dados/treinador.txt");
	salvar_equipe("dados/equipe.txt");
	salvar_batalha("dados/batalha.txt");
	salvar_turno("dados/turno.txt");
	salvar_resultado("dados/resultado.txt");
	salvar_estatistica("dados/estatistica.txt");
	salvar_ranking("dados/ranking.txt");
}


//PERSISTENCIA EM POKEDEX.C
void carregar_pokedex(const char *caminho){

	FILE *f = fopen(caminho, "r");
	if(f == NULL){
		printf("ERRO: Não foi possível abrir %s para leitura. Criando vazio.\n",caminho);
		pokedex_tam = 0;
		set_proximo_id_pokedex(1);
		return;
	}
	
	pokedex_tam = 0;
	int maior_id = 0;
	
	while (pokedex_tam < MAX_POKEDEX && fscanf(f, "%d;%29[^;];%d;%d;%d;%d;%d;%d,%d,%d\n",
	&pokedex_catalogo[pokedex_tam].id_pokedex, &pokedex_catalogo[pokedex_tam].nome,
	&pokedex_catalogo[pokedex_tam].hp_base, &pokedex_catalogo[pokedex_tam].sp_base,
	&pokedex_catalogo[pokedex_tam].atk_base, &pokedex_catalogo[pokedex_tam].def_base,
	&pokedex_catalogo[pokedex_tam].vel_base,
	//Lendo os 3 elementos do vetor de ações:
	&pokedex_catalogo[pokedex_tam].acao_id[0],
	&pokedex_catalogo[pokedex_tam].acao_id[1],
	&pokedex_catalogo[pokedex_tam].acao_id[2]) == 10){
		if (pokedex_catalogo[pokedex_tam].id_pokedex > maior_id) {
            maior_id = pokedex_catalogo[pokedex_tam].id_pokedex;
        }
        pokedex_tam++;
	}
	set_proximo_id_pokedex(maior_id+1);
	fclose(f);
	
	printf("arquivo %s lido com sucesso!\n",caminho);
}

void salvar_pokedex(const char *caminho){
	FILE* f = fopen(caminho,"w");
	if(f == NULL){
		printf("ERRO: Não foi possível abrir %s para gravação.\n", caminho);
		return;
	}
	int i;
	for(i=0;i<pokedex_tam;i++){
		fprintf(f,"%d;%s;%d;%d;%d;%d;%d;%d,%d,%d\n",
		pokedex_catalogo[i].id_pokedex, pokedex_catalogo[i].nome,
		pokedex_catalogo[i].hp_base, pokedex_catalogo[i].sp_base,
		pokedex_catalogo[i].atk_base, pokedex_catalogo[i].def_base,
		pokedex_catalogo[i].vel_base,
		//Escrevendo os 4 elementos do vetor de ações:
		pokedex_catalogo[i].acao_id[0],
		pokedex_catalogo[i].acao_id[1],
		pokedex_catalogo[i].acao_id[2]);
	}
	fclose(f);
}

//PERSISTENCIA EM POKEMON.C
void carregar_pokemon(const char *caminho) {
    FILE *f = fopen(caminho, "r");
    if(f == NULL){
        printf("ERRO: Não foi possível abrir %s para leitura. Criando vazio.\n", caminho);
        pokemon_tam = 0;
        set_proximo_id_pokemon(1);
        return;
    }
    
    pokemon_tam = 0;
    int maior_id = 0;
    
    // Formato: id_pokemon;id_pokedex;hp_atual;sp_atual;vivo
    while (pokemon_tam < MAX_POKEMON && 
           fscanf(f, "%d;%d;%d;%d;%d\n",
           &pokemon_catalogo[pokemon_tam].id_pokemon, 
           &pokemon_catalogo[pokemon_tam].id_pokedex,
           &pokemon_catalogo[pokemon_tam].hp_atual,
           &pokemon_catalogo[pokemon_tam].sp_atual,
           &pokemon_catalogo[pokemon_tam].vivo
           ) == 5){
        
        if (pokemon_catalogo[pokemon_tam].id_pokemon > maior_id) {
            maior_id = pokemon_catalogo[pokemon_tam].id_pokemon;
        }
        pokemon_tam++;
    }
    set_proximo_id_pokemon(maior_id + 1);
    fclose(f);
    
    printf("arquivo %s lido com sucesso!\n", caminho);
}

void salvar_pokemon(const char *caminho) {
    FILE* f = fopen(caminho, "w");
    if(f == NULL){
        printf("ERRO: Não foi possível abrir %s para gravação.\n", caminho);
        return;
    }
    
    for(int i = 0; i < pokemon_tam; i++){
        fprintf(f, "%d;%d;%d;%d;%d\n",
        pokemon_catalogo[i].id_pokemon, 
        pokemon_catalogo[i].id_pokedex,
        pokemon_catalogo[i].hp_atual,
        pokemon_catalogo[i].sp_atual,
        pokemon_catalogo[i].vivo);
    }
    fclose(f);
}


//PERSISTENCIA EM ACAO.C
void carregar_acao(const char *caminho){

	FILE *f = fopen(caminho, "r");
	if(f == NULL){
		printf("ERRO: Não foi possível abrir %s para leitura. Criando vazio.\n",caminho);
		acoes_tam = 0;
		set_proximo_id_acao(1);
		return;
	}
	
	acoes_tam = 0;
	int maior_id = 0;
	
	while (acoes_tam < MAX_ACAO && fscanf(f, "%d;%29[^;];%d;%d;%d\n",
	&acoes[acoes_tam].id_acao, &acoes[acoes_tam].nome, &acoes[acoes_tam].poder, &acoes[acoes_tam].custo_sp, &acoes[acoes_tam].preco) == 5){
		if (acoes[acoes_tam].id_acao > maior_id) {
            maior_id = acoes[acoes_tam].id_acao;
        }
        acoes_tam++;
	}
	set_proximo_id_acao(maior_id+1);
	fclose(f);
	
	printf("arquivo %s lido com sucesso!\n", caminho);
}

void salvar_acao(const char *caminho){
	FILE* f = fopen(caminho,"w");
	if(f == NULL){
		printf("ERRO: Não foi possível abrir %s para gravação.\n", caminho);
		return;
	}
	int i;
	for(i=0;i<acoes_tam;i++){
		fprintf(f,"%d;%s;%d;%d;%d\n", acoes[i].id_acao, acoes[i].nome, acoes[i].poder, acoes[i].custo_sp, acoes[i].preco);
	}
	
	fclose(f);
}

// PERSISTENCIA EM TREINADOR.C

void carregar_treinador(const char *caminho){
    FILE *f = fopen(caminho, "r");
    if(f == NULL){
        printf("ERRO: Não foi possível abrir %s para leitura. Criando vazio.\n", caminho);
        treinadores_tam = 0;
        set_proximo_id_treinador(1);
        return;
    }
    
    treinadores_tam = 0;
    int maior_id = 0;
    
    // Formato: id_treinador;nome;pontos;id_equipe
    // 4 especificadores: %d;%49[^;];%d;%d
    while (treinadores_tam < MAX_TREINADOR && 
           fscanf(f, "%d;%49[^;];%d;%d\n",
           &treinadores[treinadores_tam].id_treinador, 
           treinadores[treinadores_tam].nome,
           &treinadores[treinadores_tam].pontos, 
           &treinadores[treinadores_tam].id_equipe
           ) == 4){ // Deve ler 4 itens
        
        if (treinadores[treinadores_tam].id_treinador > maior_id) {
            maior_id = treinadores[treinadores_tam].id_treinador;
        }
        treinadores_tam++;
    }
    set_proximo_id_treinador(maior_id + 1);
    fclose(f);
    
    printf("arquivo %s lido com sucesso!\n", caminho);
}

void salvar_treinador(const char *caminho){
    FILE* f = fopen(caminho, "w");
    if(f == NULL){
        printf("ERRO: Não foi possível abrir %s para gravação.\n", caminho);
        return;
    }
    
    for(int i = 0; i < treinadores_tam; i++){
        fprintf(f, "%d;%s;%d;%d\n",
        treinadores[i].id_treinador, 
        treinadores[i].nome,
        treinadores[i].pontos,
        treinadores[i].id_equipe);
    }
    fclose(f);
}

// PERSISTENCIA EM EQUIPE.C
void carregar_equipe(const char *caminho){
    FILE *f = fopen(caminho, "r");
    if(f == NULL){
        printf("ERRO: Não foi possível abrir %s para leitura. Criando vazio.\n", caminho);
        equipes_tam = 0;
        set_proximo_id_equipe(1);
        return;
    }
    
    equipes_tam = 0;
    int maior_id = 0;
    
    // Formato: id_equipe;nome;pkm_id[0],pkm_id[1],pkm_id[2];id_treinador
    while (equipes_tam < MAX_EQUIPE && 
           fscanf(f, "%d;%49[^;];%d,%d,%d;%d\n",
           &equipes[equipes_tam].id_equipe, 
           equipes[equipes_tam].nome, 
           &equipes[equipes_tam].pokemon_id[0], 
           &equipes[equipes_tam].pokemon_id[1],
           &equipes[equipes_tam].pokemon_id[2],
           &equipes[equipes_tam].id_treinador
           ) == 6){ // Deve ler 6 itens
        
        if (equipes[equipes_tam].id_equipe > maior_id) {
            maior_id = equipes[equipes_tam].id_equipe;
        }
        equipes_tam++;
    }
    set_proximo_id_equipe(maior_id + 1);
    fclose(f);
    
    printf("arquivo %s lido com sucesso!\n", caminho);
}

void salvar_equipe(const char *caminho){
    FILE* f = fopen(caminho, "w");
    if(f == NULL){
        printf("ERRO: Não foi possível abrir %s para gravação.\n", caminho);
        return;
    }
    
    for(int i = 0; i < equipes_tam; i++){
        // ?? CORREÇÃO: Formato alterado para escrever os IDs de Pokémon separados por vírgula
        fprintf(f, "%d;%s;%d,%d,%d;%d\n",
        equipes[i].id_equipe, 
        equipes[i].nome,
        equipes[i].pokemon_id[0], // Vírgula
        equipes[i].pokemon_id[1], // Vírgula
        equipes[i].pokemon_id[2], // Ponto e vírgula
        equipes[i].id_treinador);
    }
    fclose(f);
}


// PERSISTENCIA EM BATALHA.C
void carregar_batalha(const char *caminho){
    FILE *f = fopen(caminho, "r");
    if(f == NULL){
        printf("ERRO: Não foi possível abrir %s para leitura. Criando vazio.\n", caminho);
        batalha_tam = 0;
        set_proximo_id_batalha(1);
        return;
    }
    
    batalha_tam = 0;
    int maior_id = 0;
    
    // Formato: 10 campos inteiros separados por ponto e vírgula
    while (batalha_tam < MAX_BATALHA && 
           fscanf(f, "%d;%d;%d;%d;%d;%d;%d;%d;%d;%d\n",
           &batalha_catalogo[batalha_tam].id_batalha, 
           &batalha_catalogo[batalha_tam].equipe1_id,
           &batalha_catalogo[batalha_tam].equipe2_id,
           &batalha_catalogo[batalha_tam].pokemon_ativo_eq1,
           &batalha_catalogo[batalha_tam].pokemon_ativo_eq2,
           &batalha_catalogo[batalha_tam].pokemons_derrotados_eq1,
           &batalha_catalogo[batalha_tam].pokemons_derrotados_eq2,
           &batalha_catalogo[batalha_tam].turnos_total,
           &batalha_catalogo[batalha_tam].status,
           &batalha_catalogo[batalha_tam].vencedor_id
           ) == 10){ // Deve ler 10 inteiros
        
        if (batalha_catalogo[batalha_tam].id_batalha > maior_id) {
            maior_id = batalha_catalogo[batalha_tam].id_batalha;
        }
        batalha_tam++;
    }
    set_proximo_id_batalha(maior_id + 1);
    fclose(f);
    
    printf("arquivo %s lido com sucesso!\n", caminho);
}

void salvar_batalha(const char *caminho){
    FILE* f = fopen(caminho, "w");
    if(f == NULL){
        printf("ERRO: Não foi possível abrir %s para gravação.\n", caminho);
        return;
    }
    
    for(int i = 0; i < batalha_tam; i++){
        fprintf(f, "%d;%d;%d;%d;%d;%d;%d;%d;%d;%d\n",
        batalha_catalogo[i].id_batalha, 
        batalha_catalogo[i].equipe1_id,
        batalha_catalogo[i].equipe2_id,
        batalha_catalogo[i].pokemon_ativo_eq1,
        batalha_catalogo[i].pokemon_ativo_eq2,
        batalha_catalogo[i].pokemons_derrotados_eq1,
        batalha_catalogo[i].pokemons_derrotados_eq2,
        batalha_catalogo[i].turnos_total,
        batalha_catalogo[i].status,
        batalha_catalogo[i].vencedor_id);
    }
    fclose(f);
}


// PERSISTENCIA EM TURNO.C
void carregar_turno(const char *caminho){
    FILE *f = fopen(caminho, "r");
    if(f == NULL){
        printf("ERRO: Não foi possível abrir %s para leitura. Criando vazio.\n", caminho);
        turnos_tam = 0;
        set_proximo_id_turno(1);
        return;
    }
    
    turnos_tam = 0;
    int maior_id = 0;
    
    // Formato: 12 campos inteiros separados por ponto e vírgula
    while (turnos_tam < MAX_TURNO && 
           fscanf(f, "%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d\n",
           &log_turnos[turnos_tam].turno_id,
           &log_turnos[turnos_tam].batalha_id,
           &log_turnos[turnos_tam].numero,
           &log_turnos[turnos_tam].pokemon1_id,
           &log_turnos[turnos_tam].pokemon2_id,
           &log_turnos[turnos_tam].acao1_id,
           &log_turnos[turnos_tam].acao2_id,
           &log_turnos[turnos_tam].dano_causado_p1,
           &log_turnos[turnos_tam].dano_causado_p2,
           &log_turnos[turnos_tam].primeiro_agir,
           &log_turnos[turnos_tam].hp1_pos,
           &log_turnos[turnos_tam].hp2_pos
           ) == 12){ // Deve ler 12 inteiros
        
        if (log_turnos[turnos_tam].turno_id > maior_id) {
            maior_id = log_turnos[turnos_tam].turno_id;
        }
        turnos_tam++;
    }
    set_proximo_id_turno(maior_id + 1);
    fclose(f);
    
    printf("arquivo %s lido com sucesso!\n", caminho);
}

void salvar_turno(const char *caminho){
    FILE* f = fopen(caminho, "w");
    if(f == NULL){
        printf("ERRO: Não foi possível abrir %s para gravação.\n", caminho);
        return;
    }
    
    for(int i = 0; i < turnos_tam; i++){
        fprintf(f, "%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d\n",
        log_turnos[i].turno_id,
        log_turnos[i].batalha_id,
        log_turnos[i].numero,
        log_turnos[i].pokemon1_id,
        log_turnos[i].pokemon2_id,
        log_turnos[i].acao1_id,
        log_turnos[i].acao2_id,
        log_turnos[i].dano_causado_p1,
        log_turnos[i].dano_causado_p2,
        log_turnos[i].primeiro_agir,
        log_turnos[i].hp1_pos,
        log_turnos[i].hp2_pos);
    }
    fclose(f);
}

//PERSISTENCIA EM RESULTADO.C
void carregar_resultado(const char *caminho){
    FILE *f = fopen(caminho, "r");
    if(f == NULL){
        printf("ERRO: Não foi possível abrir %s para leitura. Criando vazio.\n", caminho);
        resultados_tam = 0;
        set_proximo_id_resultado(1);
        return;
    }
    
    resultados_tam = 0;
    int maior_id = 0;
    
    // Formato: 6 campos inteiros separados por ponto e vírgula
    while (resultados_tam < MAX_RESULTADO && 
           fscanf(f, "%d;%d;%d;%d;%d;%d\n",
           &resultados[resultados_tam].id_resultado,
           &resultados[resultados_tam].batalha_id,
           &resultados[resultados_tam].vencedor_id,
           &resultados[resultados_tam].perdedor_id,
           &resultados[resultados_tam].total_turnos,
           &resultados[resultados_tam].pontos_ganhos
           ) == 6){ // Deve ler 6 inteiros
        
        if (resultados[resultados_tam].id_resultado > maior_id) {
            maior_id = resultados[resultados_tam].id_resultado;
        }
        resultados_tam++;
    }
    set_proximo_id_resultado(maior_id + 1);
    fclose(f);
    
    printf("arquivo %s lido com sucesso!\n", caminho);
}

void salvar_resultado(const char *caminho){
    FILE* f = fopen(caminho, "w");
    if(f == NULL){
        printf("ERRO: Não foi possível abrir %s para gravação.\n", caminho);
        return;
    }
    
    for(int i = 0; i < resultados_tam; i++){
        fprintf(f, "%d;%d;%d;%d;%d;%d\n",
        resultados[i].id_resultado,
        resultados[i].batalha_id,
        resultados[i].vencedor_id,
        resultados[i].perdedor_id,
        resultados[i].total_turnos,
        resultados[i].pontos_ganhos);
    }
    fclose(f);
}



// PERSISTENCIA EM ESTATISTICA.C
void carregar_estatistica(const char *caminho){
    FILE *f = fopen(caminho, "r");
    if(f == NULL){
        printf("AVISO: Nao foi possivel abrir %s para leitura. Inicializando estatisticas.\n", caminho);
        // Garante que a struct global comece zerada
        memset(&estatistica_global, 0, sizeof(estatistica)); 
        return;
    }
    
    // Tenta ler 6 itens para a struct global
    int lidos = fscanf(f, "%d;%d;%d;%f;%d;%d\n",
           &estatistica_global.id,
           &estatistica_global.total_batalhas,
           &estatistica_global.total_turnos,
           &estatistica_global.media_turnos, // float
           &estatistica_global.maior_dano,
           &estatistica_global.id_melhor_equipe
           );
    if (lidos == 6) {
        printf("arquivo %s lido com sucesso! Estatisticas carregadas.\n", caminho);
    } else {
         // Se falhou (arquivo vazio ou incompleto), zera a struct global
         memset(&estatistica_global, 0, sizeof(estatistica)); 
         printf("AVISO: Arquivo %s vazio ou incompleto. Inicializando com zero.\n", caminho);
    }
    fclose(f);
}

void salvar_estatistica(const char *caminho){
    FILE* f = fopen(caminho, "w");
    if(f == NULL){
        printf("ERRO: Nao foi possivel abrir %s para gravacao.\n", caminho);
        return;
    }
    
    // Salva apenas uma única linha (a struct global)
    fprintf(f, "%d;%d;%d;%f;%d;%d\n",
        estatistica_global.id,
        estatistica_global.total_batalhas,
        estatistica_global.total_turnos,
        estatistica_global.media_turnos,
        estatistica_global.maior_dano,
        estatistica_global.id_melhor_equipe);

    fclose(f);
}




//PERSISTENCIA EM RANKING.C
void carregar_ranking(const char *caminho){
    FILE *f = fopen(caminho, "r");
    if(f == NULL){
        printf("ERRO: Nao foi possivel abrir %s para leitura. Criando vazio.\n", caminho);
        ranking_tam = 0;
        set_proximo_id_ranking(1);
        return;
    }
    
    ranking_tam = 0;
    int maior_id = 0;
    
    // Formato: 8 inteiros, 1 string (nome_equipe), 1 float (aproveitamento)
    while (ranking_tam < MAX_RANKING && 
           fscanf(f, "%d;%d;%d;%49[^;];%d;%d;%d;%f;%d\n",
           &ranking_catalogo[ranking_tam].id,
           &ranking_catalogo[ranking_tam].posicao,
           &ranking_catalogo[ranking_tam].equipe_id,
           ranking_catalogo[ranking_tam].nome_equipe,
           &ranking_catalogo[ranking_tam].pontos,
           &ranking_catalogo[ranking_tam].vitorias,
           &ranking_catalogo[ranking_tam].derrotas,
           &ranking_catalogo[ranking_tam].aproveitamento, // float
           &ranking_catalogo[ranking_tam].sequencia_vitorias
           ) == 9){ // Deve ler 9 itens
        
        if (ranking_catalogo[ranking_tam].id > maior_id) {
            maior_id = ranking_catalogo[ranking_tam].id;
        }
        ranking_tam++;
    }
    set_proximo_id_ranking(maior_id + 1);
    fclose(f);
    
    printf("arquivo %s lido com sucesso!\n", caminho);
}

void salvar_ranking(const char *caminho){
    FILE* f = fopen(caminho, "w");
    if(f == NULL){
        printf("ERRO: Nao foi possivel abrir %s para gravacao.\n", caminho);
        return;
    }
    
    for(int i = 0; i < ranking_tam; i++){
        fprintf(f, "%d;%d;%d;%s;%d;%d;%d;%f;%d\n",
        ranking_catalogo[i].id,
        ranking_catalogo[i].posicao,
        ranking_catalogo[i].equipe_id,
        ranking_catalogo[i].nome_equipe,
        ranking_catalogo[i].pontos,
        ranking_catalogo[i].vitorias,
        ranking_catalogo[i].derrotas,
        ranking_catalogo[i].aproveitamento,
        ranking_catalogo[i].sequencia_vitorias);
    }
    fclose(f);
}


