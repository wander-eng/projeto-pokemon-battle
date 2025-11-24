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
	carregar_acao("dados/acao.txt");
}
void salvar_tudo(){
	salvar_acao("dados/acao.txt");
}

//PERSISTENCIA EM ACAO.C
void carregar_acao(const char *caminho){

	FILE *f = fopen(caminho, "r");
	if(f == NULL){
		printf("ERRO: Não foi possível abrir %s para leitura. Criando vazio.\n",caminho);
		acoes_tam = 0;
		set_proximo_id_acao(1);
		pausar();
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
	
	printf("arquivo lido com sucesso!");
	pausar();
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
