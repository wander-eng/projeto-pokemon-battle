#include <stdio.h>
#include <stdlib.h>
#include "menu.h"
#include "persistencia.h"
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


int main(int argc, char *argv[]) {
	int opcao;
	do{
		printf("MENU POKEMON BATTLE\n");
		printf("1. Batalha 1v1\n"); //Aqui virá a função iniciar batalha
		printf("2. Gerenciar Pokedex\n"); //CRUD do Pokedex: criação, listar, atualizar já existentes e deletar já existentes
		printf("3. Gerenciar Equipes\n");
		printf("4. Gerenciar Treinadores\n");		
		printf("5. Menu de acoes\n");		
		printf("6. Estatisticas\n");		
		printf("7. Ranking\n");		
		printf("0. Sair\n");	
		
		scanf("%d",&opcao);
		switch (opcao){
			case 1:
				//Batalha 1v1 aqui
			break;
			case 2:
				//Gerenciar pokedex aqui
			break;
			case 3:
				//Gerenciar equipes aqui
			break;
			case 4:
				//Gerenciar treinadores aqui
			break;
			case 5:
				//Gerenciar ações aqui
			break;
			case 6:
				//Estatisticas aqui
			break;
			case 7:
				//ranking aqui
			break;
			case 0:
				printf("Saindo...");
			break;
			default:
				printf("Opcao invalida! Tente novamente!");
			break;
		}
	}while(opcao!=0);
	return 0;
}
