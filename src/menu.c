//menu.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "menu.h"
#include "utils.h"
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

void menu_principal(){
	int opcao;
	do{
		limpar_tela();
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
		limpar_buffer();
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
				menu_acao();
			break;
			case 6:
				//Estatisticas aqui
			break;
			case 7:
				//ranking aqui
			break;
			case 0:
				printf("Saindo...\n");
			break;
			default:
				printf("Opcao invalida! Tente novamente!\n");
				pausar();
				continue;
			break;
		}
	}while(opcao!=0);
}


//[OPÇÃO 2]: GERENCIAR POKEDEX:
void menu_pokedex(){
	int opcao;
	do{
		limpar_tela();
		printf("GERENCIAMENTO DA POKEDEX\n");
		printf("1. Criar nova especie\n"); 
		printf("2. Listar especies\n");    
		printf("3. Atualizar pokedex\n");
		printf("4. Deletar especie\n");	
		printf("0. Sair\n");	//Essa opção encerra o menu atual e sobe para o menu nivel acima.

		scanf("%d",&opcao);
		limpar_buffer();
		
		switch (opcao){
			case 1:
				menu_criar_pokedex();
			break;
			case 2:
				menu_listar_pokedex(); 
			break;
			case 3:
				menu_atualizar_pokedex();
			break;
			case 4:
				menu_deletar_pokedex();	
			break;
			case 0:
				printf("Saindo...\n");
			break;
			default:
				printf("Opcao invalida! Tente novamente!\n");
				pausar();
				continue;
			break;	
		}	
	}while(opcao != 0);
}
void menu_criar_pokedex(){
}
void menu_listar_pokedex(){
}
void menu_atualizar_pokedex(){
}
void menu_deletar_pokedex(){
}



//[OPÇÃO 5]: Gerenciar ações de pokemons
void menu_acao(){
	int opcao;
	do{
		limpar_tela();
		printf("GERENCIAMENTO DE ACOES\n");
		printf("1. Criar nova ação\n"); 
		printf("2. Listar ações\n");    
		printf("3. Atualizar ações\n");
		printf("4. Deletar ações\n");	
		printf("0. Sair\n");	//Essa opção encerra o menu atual e sobe para o menu nivel acima.

		scanf("%d",&opcao);
		limpar_buffer();
		
		switch (opcao){
			case 1:
				menu_criar_acao();
			break;
			case 2:
				menu_listar_acao(); 
			break;
			case 3:
				menu_atualizar_acao();
			break;
			case 4:
				menu_deletar_acao();	
			break;
			case 0:
				printf("Saindo...\n");
			break;
			default:
				printf("Opcao invalida! Tente novamente!\n");
				pausar();
				continue;
			break;	
		}	
	}while(opcao != 0);
}

void menu_criar_acao(){
	char continuar;
	char nova_acao_nome[30];
	int controle;
	int nova_acao_poder,nova_acao_custosp,nova_acao_preco;

	do{
		limpar_tela();
		
		printf("CRIACAO DE ACOES\n");
		printf("1. Informe o nome da nova ação (30 caracteres):\n");
		fgets(nova_acao_nome, sizeof(nova_acao_nome), stdin);
		nova_acao_nome[strcspn(nova_acao_nome, "\n")] = '\0';
		printf("2. Informe o poder da nova ação:\n"); 
		scanf("%d",&nova_acao_poder);
		limpar_buffer();
		printf("3. Informe o custo de SP da nova ação:\n");
		scanf("%d",&nova_acao_custosp);
		limpar_buffer();
		printf("4. Informe o preço da nova ação:\n");
		scanf("%d",&nova_acao_preco);
		limpar_buffer();	
		
		controle = criar_acao(nova_acao_nome, nova_acao_poder, nova_acao_custosp, nova_acao_preco); //retorna 1 para sucesso e 0 para falha
		
		if(controle==0){
			printf("Criacao falhou. Deseja tentar novamente? Digite: S ou N\n");
		}else{
			printf("Criacao bem sucedida. Deseja criar outra acao? Digite: S ou N\n");
		}
		
		
		do{
			if(scanf(" %c",&continuar) != 1){
				limpar_buffer();
				continue;
			}
			
			continuar=toupper(continuar);
			limpar_buffer();
			
			if (continuar != 'S' && continuar != 'N') {
            	printf("Opção inválida. Por favor, digite 'S' para Sim ou 'N' para Não.\n");
       		}	
		}while(continuar!='S' && continuar!='N');
	}while(continuar=='S');
}

void menu_listar_acao(){
	char continuar;
	limpar_tela();
	listar_acao();
	do{	
		printf("Retornar ao menu anterior? [S/N]");
		if(scanf(" %c",&continuar) != 1){
			limpar_buffer();
			continue;
		}	
		limpar_buffer();
		continuar=toupper(continuar);
		if(continuar != 'S' && continuar != 'N'){
			printf("Opção inválida. Por favor, digite 'S' para Sim ou 'N' para Não.\n");
            pausar();
		}
	}while(continuar!='S');
}
 
void menu_atualizar_acao(){
	char resposta; // variável para controle do loop interação do usuário no fim do loop externo;
	int opcao; //escolhe o que será atualizado e controla o loop interno
	int id_att;
	do{//loop para repetir a requisição de alteração
		limpar_tela();
		printf("Digite o id da acao a ser atualizada:\n");
		scanf("%d",&id_att);
		limpar_buffer();
		
		acao* acao_att = obter_acao(id_att);
		if (acao_att == NULL){
			printf("Acao nao encontrada!\n");
			pausar();
			limpar_tela();
			continue;//reinicia o loop do "do-while" atual, para pedir novo id
		}
		
		do{//loop de edição da id informada, controlada pela opção. 
			limpar_tela();	
			//primeiramente, exibir datalhes atuais
			exibir_acao(id_att);
			//perguntar ao usuário o que quer alterar
			printf("\n--- O que deseja alterar? ---\n");
	        printf("1. Nome\n2. Poder\n3. Custo SP\n4. Preço\n");
	        printf("0. Salvar e Sair\n");
	        printf("Escolha uma opção:\n");
	        //verificar e tratar se o usuário digitou nada ou algo não-numérico. "Continue" reinicia o loop do-while:
	        if (scanf("%d", &opcao) != 1) {
	            printf("Entrada inválida. Tente novamente.\n");
	            limpar_buffer(); // Limpa buffer para retirar da memória o que teve de entrada.
	            continue;//volta para o começo do do-while
			}
			limpar_buffer();//foi lido um número, então deve se limpar a memória.
			//Nesse ponto, temos uma entrada válida para opção:
			if (opcao == 0) {
	            printf("Saiu do modo de edição. Alterações salvas.\n");
	        } else if (opcao >= 1 && opcao <= 4) {
	            //Chamar a função de atualização específica (do módulo acao.c)
	            atualizar_acao(id_att, opcao); 
	        } else {
	            printf("Opção inválida. Escolha entre 0 e 4.\n");
	        }
			pausar(); //Pede para o usuário pressionar enter para continuar
		}while(opcao!=0);
		printf("Deseja atualizar outra Ação? (S/N)\n");
        scanf(" %c", &resposta);
        limpar_buffer();
		resposta = toupper(resposta);
	}while(resposta == 'S');
}

void menu_deletar_acao(){
	int id_del;
	char continuar;
	do{
		limpar_tela();
		printf("Informe o id da ação a ser deletada:\n");
		scanf("%d",&id_del);
		limpar_buffer();
		deletar_acao(id_del);
		do{
			printf("Deseja deletar outra ação? [S/N]\n");
			if(scanf(" %c",&continuar) != 1){
				limpar_buffer();
				continue;
			}	
			limpar_buffer();
			continuar=toupper(continuar);
			if(continuar != 'S' && continuar != 'N'){
				printf("Opção inválida. Por favor, digite 'S' para Sim ou 'N' para Não.\n");
	            pausar();
			}
		}while(continuar != 'S' && continuar != 'N');
	}while(continuar == 'S');
}
