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
		printf("3. Gerenciar Equipes e seus Pokémons\n");
		printf("4. Gerenciar Treinadores\n");		
		printf("5. Menu de acoes\n");		
		printf("6. Estatisticas\n");		
		printf("7. Ranking\n");		
		printf("0. Sair\n");	
		
		scanf("%d",&opcao);
		limpar_buffer();
		switch (opcao){
			case 1:
				menu_batalha();
			break;
			case 2:
				menu_pokedex();
			break;
			case 3:
				menu_equipe();
			break;
			case 4:
				menu_treinador();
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

//[OPÇÃO 1]: Batalha

void menu_batalha(){
	int opcao;
	do{
		limpar_tela();
		printf("========MENU DE BATALHA========\n");
		printf("1.Iniciar nova batalha\n");
		printf("2.Histórico de batalhas\n");
		printf("0.Voltar ao menu principal\n");
		if (scanf("%d", &opcao) != 1) {
            limpar_buffer();
            continue;
        }
		switch (opcao){
			case 1:
				menu_iniciar_batalha();
			break;
			case 2:
				menu_historico_batalha();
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

void menu_iniciar_batalha(){
	int eq1,eq2;
	int id_nova_batalha;
	batalha* ponteiro_batalha;
	equipe *p_eq1, *p_eq2; // Para checagem de NULL

	do{
		limpar_tela();
		//Recebendo o ID das duas equipes que irão se enfrentar:
		printf("========INICIANDO NOVA BATALHA 1v1========\n");
		printf("Selecione as duas equipes competidoras:\n");
		listar_equipe();
		
		printf("ID da equipe 1:\n");
		if (scanf("%d",&eq1) != 1){
			limpar_buffer(); 
			continue; 
		}
		limpar_buffer();
		
		printf("ID da equipe 2:\n");
		if (scanf("%d",&eq2) != 1){
			limpar_buffer();
			continue;	
		}
		limpar_buffer();
		p_eq1 = obter_equipe(eq1);
		p_eq2 = obter_equipe(eq2);
		//Validação
		if (p_eq1 == NULL || p_eq2 == NULL) {
            printf("ERRO: Uma ou ambas as equipes não foram encontradas. Tente novamente.\n");
            pausar();
            continue;
        }
        if (eq1 == eq2) {
            printf("ERRO: As equipes devem ser diferentes. Tente novamente.\n");
            pausar();
            continue;
        }
        
            // 2. CRIAÇÃO E INÍCIO DO FLUXO DE BATALHA
        id_nova_batalha = iniciar_batalha(eq1, eq2);

        if (id_nova_batalha > 0) {
            // Se a batalha foi criada com sucesso, executa o loop principal
            ponteiro_batalha = obter_batalha(id_nova_batalha);
            
            if (ponteiro_batalha != NULL) {
                executar_batalha(ponteiro_batalha);//inicia a batalha
            }
        } else {
            printf("A Batalha não pôde ser iniciada. Verifique se os Pokemons ativos são válidos na base de dados.\n");
        }
        
        break; // Sai após a tentativa de batalha
	}while(1);
}

void menu_historico_batalha(){
	int opcao;
	listar_batalhas();
	do{
		printf("=====================================================\n");
		printf("===================MENU DE OPÇÕES:===================\n");
		printf("1. Ver uma batalha em detalhes\n");
		printf("2. Voltar ao menur anterior\n");
		scanf("%d", &opcao);
		limpar_buffer();
		switch (opcao){
			case 1:
				menu_historico_batalha_esp();
			break;
			case 2:
				printf("Saindo...\n");
			break;
			default:
				printf("Opcao invalida! Tente novamente!\n");
				pausar();
				continue;
			break;
		}
	}while(opcao!=2);
}

void menu_historico_batalha_esp(){
	int opcao;
	char continuar;
	do{
		printf("Informe o ID da batalha a ser conferida:\n");
		scanf("%d",&opcao);
		limpar_buffer();
		listar_turnos_batalha(opcao);
		do{	
			printf("Retornar ao menu anterior? [S/N]\n");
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
	}while(continuar=='S');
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
	char continuar;//Variavel para interação do usuario.
	char nova_pokedex_nome[30];
	int nova_pokedex_hp,nova_pokedex_sp,nova_pokedex_atk,nova_pokedex_def,nova_pokedex_vel;
	int nova_pokedex_acoes[3];
	int controle;//Recebe o retorno da função criar_pokedex(). Se 1, sucesso. Se 0, falha.
	do{
		limpar_tela();
		
		printf("CRIACAO DE ACOES\n");
		printf("1. Informe o nome da nova especie de pokemon (29 caracteres):\n");
		fgets(nova_pokedex_nome, sizeof(nova_pokedex_nome), stdin);
		nova_pokedex_nome[strcspn(nova_pokedex_nome, "\n")] = '\0';
		limpar_buffer();
		printf("2. Informe o HP base da nova especie:\n"); 
		scanf("%d",&nova_pokedex_hp);
		limpar_buffer();
		printf("3. Informe o SP base da nova especie:\n");
		scanf("%d",&nova_pokedex_sp);
		limpar_buffer();
		printf("4. Informe o atk base da nova especie:\n");
		scanf("%d",&nova_pokedex_atk);
		limpar_buffer();	
		printf("5. Informe a def base da nova especie:\n");
		scanf("%d",&nova_pokedex_def);
		limpar_buffer();
		printf("6. Informe o vel base da nova especie:\n");
		scanf("%d",&nova_pokedex_vel);
		limpar_buffer();
		listar_acao();
    	printf("7. Escolha as quatro ações do novo pokemon:\n");
    	int i;
	    for(i=0;i<3;i++){
	    	printf("ID da %da ação:\n",i+1);
	    	scanf("%d",&nova_pokedex_acoes[i]);
	    	limpar_buffer();
		}		
		
		controle = criar_pokedex(nova_pokedex_nome, nova_pokedex_hp, nova_pokedex_sp, nova_pokedex_atk,
		nova_pokedex_def, nova_pokedex_vel, nova_pokedex_acoes); 
		//criar_pokedex retorna 1 para sucesso e 0 para falha
		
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
void menu_listar_pokedex(){
	char continuar;
	limpar_tela();
	listar_pokedex();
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
void menu_atualizar_pokedex(){
	char resposta; // variável para controle do loop interação do usuário no fim do loop externo;
	int opcao; //escolhe o que será atualizado e controla o loop interno
	int id_att;
	do{//loop para repetir a requisição de alteração
		limpar_tela();
		printf("Digite o id da especie cadastrada a ser atualizada:\n");
		scanf("%d",&id_att);
		limpar_buffer();
		
		pokedex* pokedex_att = obter_pokedex(id_att);
		if (pokedex_att == NULL){
			printf("Especie não encontrada!\n");
			pausar();
			limpar_tela();
			continue;//reinicia o loop do "do-while" atual, para pedir novo id
		}
		
		do{//loop de edição da id informada, controlada pela opção. 
			limpar_tela();	
			//primeiramente, exibir datalhes atuais
			exibir_pokedex(id_att);
			//perguntar ao usuário o que quer alterar
			printf("\n--- O que deseja alterar? ---\n");
	        printf("1. Nome\n2. HP Base\n3. SP Base\n4. ATK Base\n5. DEF Base\n6. VEL Base\n7. Ações\n");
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
	        } else if (opcao >= 1 && opcao <= 7) {
	            //Chamar a função de atualização específica (do módulo pokedex.c)
	            atualizar_pokedex(id_att, opcao); 
	        } else {
	            printf("Opção inválida. Escolha entre 0 e 7.\n");
	        }
			pausar(); //Pede para o usuário pressionar enter para continuar
		}while(opcao!=0);
		printf("Deseja atualizar outra espécie cadastrada? (S/N)\n");
        scanf(" %c", &resposta);
        limpar_buffer();
		resposta = toupper(resposta);
	}while(resposta == 'S');
}
void menu_deletar_pokedex(){
	int id_del;
	char continuar;
	do{
		limpar_tela();
		printf("======= MENU DE REMOÇÃO DE CADASTROS NA POKEDEX =======\n");
		printf("Informe o id da espécie a ser deletada:\n");
		scanf("%d",&id_del);
		limpar_buffer();
		deletar_pokedex(id_del);
		do{
			printf("Deseja deletar outra espécie? [S/N]\n");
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


//[OPÇÃO 3]: Gerenciar equipes

void menu_equipe(){
	int opcao = -1;
	do{
		limpar_tela();
		printf("========MENU GERENCIAR EQUIPES========\n");
		printf("1. Criar nova equipe\n");
		printf("2. Listar equipes\n");
		printf("3. Atualizar equipe\n");
		printf("4. Deletar equipe\n");
		printf("0. Voltar ao menu principal\n");

		if (scanf("%d", &opcao) != 1) { limpar_buffer(); continue; }
		limpar_buffer();
		
		switch (opcao){
			case 1: menu_criar_equipe(); break;
			case 2: menu_listar_equipe(); break;
			case 3:
				printf("1. Atualizar equipe\n")
			
			
			 menu_atualizar_equipe(); break;
			case 4: menu_deletar_equipe(); break;
			case 0: printf("Voltando...\n"); break;
			default: printf("Opção inválida! Tente novamente!\n"); pausar(); continue;
		}
	} while(opcao != 0);
}

void menu_criar_equipe(){
	char nome_equipe[50];
	int id_treinador_escolhido;
	int ids_instancia[3]; // IDs dos clones de Pokémon
	int id_template_escolhido;
	int controle;
    
	limpar_tela();
	printf("========CRIAR NOVA EQUIPE========\n");

	// 1. INPUT: Nome e Treinador
	printf("1. Informe o nome da nova equipe (50 caracteres):\n");
	fgets(nome_equipe, sizeof(nome_equipe), stdin);
	nome_equipe[strcspn(nome_equipe, "\n")] = '\0';

	printf("\n2. Informe o ID do Treinador dono (Use 'Listar Treinadores' se necessário):\n");
    listar_treinador();
    if (scanf("%d", &id_treinador_escolhido) != 1) { limpar_buffer(); return; }
	limpar_buffer();
    
    // Checagem se o Treinador existe já é feita em equipe.c/criar_equipe
    
	// 3. INPUT E CLONAGEM DE POKÉMONS
	printf("\n3. SELEÇÃO DE POKÉMONS (3 Slots):\n");
	listar_pokedex(); // Exibe os moldes disponíveis
	
	for (int i = 0; i < 3; i++) {
		do {
			printf("Informe o ID do MOLDE POKEDEX para o %dº Pokémon de sua equipe:\n", i + 1);
			if (scanf("%d", &id_template_escolhido) != 1) {
				limpar_buffer();
				continue;
			}
			limpar_buffer();
			
			pokedex *molde = obter_pokedex(id_template_escolhido);
			
			if (molde == NULL) {
				printf("ERRO: ID do molde Pokedex não encontrado. Tente novamente.\n");
			} else {
				// CLONAGEM: Cria a instância (struct pokemon)
				int id_clone = criar_pokemon(id_template_escolhido); 
				
				if (id_clone != 0) {
					ids_instancia[i] = id_clone; 
					printf("? %s (Instância ID %d) clonado no slot %d.\n", molde->nome, id_clone, i + 1);
					break; // Sai do do-while interno
				} else {
					printf("Falha interna ao criar instância. Tente novamente.\n");
				}
			}
		} while(1);
	}
	
	// 4. CRIAÇÃO FINAL DA EQUIPE
	controle = criar_equipe(nome_equipe, id_treinador_escolhido, ids_instancia);
    
    if (controle == 0) printf("Criação de equipe falhou.\n");
    pausar();
}

void menu_listar_equipe(){
    limpar_tela();
    listar_equipe();
    pausar();
}

void menu_atualizar_equipe(){
	int id_eq;
    int opcao;
    
	limpar_tela();
    printf("========ATUALIZAR EQUIPE========\n");
    listar_equipe();
    
	printf("Digite o ID da equipe a ser modificada:\n");
	if (scanf("%d", &id_eq) != 1) { limpar_buffer(); return; }
	limpar_buffer();
    
    equipe *eq_ptr = obter_equipe(id_eq);
    if (eq_ptr == NULL) {
        printf("ERRO: Equipe ID %d não encontrada.\n", id_eq);
        return;
    }
    
    do {
        limpar_tela();
        exibir_equipe(id_eq); 
        
        printf("\n--- O QUE DESEJA MODIFICAR? ---\n");
        printf("1. Nome da Equipe\n2. ID do Treinador Dono\n3. Gerenciar Pokémons\n0. Sair\n");
        
        if (scanf("%d", &opcao) != 1) { limpar_buffer(); continue; }
        limpar_buffer();
        
        if (opcao == 0) break;
        
        if (opcao == 3) {
            // Delega para o submenu de Pokémon
            menu_pokemon(id_eq); 
        } else {
            // Delega para a função de atualização de Equipe (Nome/Treinador ID)
            atualizar_equipe(id_eq, opcao); 
        }
        pausar();

    } while (opcao != 0);
}

void menu_deletar_equipe(){
    int id_eq;
	limpar_tela();
    printf("========DELETAR EQUIPE========\n");
    listar_equipe();
    
	printf("Digite o ID da equipe a ser DELETADA:\n");
	if (scanf("%d", &id_eq) != 1) { limpar_buffer(); return; }
	limpar_buffer();
    
    deletar_equipe(id_eq);
}


//[OPÇÃO 3.3.1]: Gerenciar Pokemons

// A função recebe o ID da equipe pai para trabalhar o contexto
void menu_pokemon(int id_equipe_pai){
    equipe *eq_ptr = obter_equipe(id_equipe_pai);
    if (eq_ptr == NULL) return; 

    int opcao = -1;
    do {
        limpar_tela();
        printf("=== GERENCIAR POKÉMONS DA EQUIPE: %s ===\n", eq_ptr->nome);
        printf("1. Listar Pokémons da Equipe\n");
        printf("2. Listar todos os Pokémons do sistema\n");
        printf("2. Deletar Pokémon de um Slot\n");
        printf("0. Voltar\n");
        
        if (scanf("%d", &opcao) != 1) { limpar_buffer(); continue; }
        limpar_buffer();
        
        switch(opcao) {
            case 1: menu_listar_pokemon(id_equipe_pai); break;
            case 2: menu_listar_pokemon(); break;
            case 2: menu_deletar_pokemon(id_equipe_pai); break;
            case 0: printf("Voltando...\n"); break;
            default: printf("Opção inválida!\n"); pausar(); break;
        }
        if (opcao != 0) pausar();

    } while (opcao != 0);
}

void menu_listar_pokemon_esp(int id_equipe_pai) {
    limpar_tela();
    exibir_equipe(id_equipe_pai); // Exibe os detalhes da equipe, incluindo slots de Pokémon
    pausar();
}

void menu_listar_pokemon() {
	limpar_tela();
	listar_pokemons();
	pausar();
}

// Implementa a lógica para deletar um Pokémon de um slot
void menu_deletar_pokemon(int id_equipe_pai) {
    equipe *eq_ptr = obter_equipe(id_equipe_pai);
    if (eq_ptr == NULL) return;
    
    int slot;
    int id_instancia_deletar;

    exibir_equipe(id_equipe_pai);
    
    printf("Informe o número do slot (1, 2 ou 3) a ser esvaziado:\n");
    if (scanf("%d", &slot) != 1) { limpar_buffer(); return; }
    limpar_buffer();
    
    // 1. Validação do Slot
    if (slot < 1 || slot > 3) {
        printf("ERRO: Slot inválido.\n");
        return;
    }
    
    id_instancia_deletar = eq_ptr->pokemon_id[slot - 1];
    
    // 2. Validação se o slot está ocupado
    if (id_instancia_deletar == 0) {
        printf("Slot já está vazio.\n");
        return;
    }

    // 3. Deleção da Instância (o clone)
    if (deletar_pokemon(id_instancia_deletar) == 1) {
        // 4. Limpeza do Slot na Struct Equipe (Desassociação)
        eq_ptr->pokemon_id[slot - 1] = 0;
        printf(" Pokémon (Instância ID %d) removido com sucesso do slot %d.\n", id_instancia_deletar, slot);
    } else {
        printf(" ERRO: Falha ao deletar a instância do Pokémon no catálogo.\n");
    }
}


//[OPÇÃO 4] MENU TREINADOR

void menu_treinador(){
    int opcao = -1;
    do {
        limpar_tela();
        printf("========MENU GERENCIAR TREINADORES========\n");
        printf("1. Criar novo treinador\n");
        printf("2. Listar treinadores\n");
        printf("3. Atualizar treinador\n");
        printf("4. Deletar treinador\n");
        printf("0. Voltar ao menu principal\n");

        if (scanf("%d", &opcao) != 1) { limpar_buffer(); continue; }
		limpar_buffer();
        
        switch(opcao) {
            case 1: menu_criar_treinador(); break;
            case 2: menu_listar_treinador(); break;
            case 3: menu_atualizar_treinador(); break;
            case 4: menu_deletar_treinador(); break;
            case 0: printf("Saindo...\n"); break;
            default: printf("Opção inválida!\n"); pausar(); break;
        }
        if (opcao != 0) pausar();

    } while (opcao != 0);
}

void menu_criar_treinador(){
    char nome_treinador[50];
    int controle;
    
    limpar_tela();
    printf("========CRIAR NOVO TREINADOR========\n");
    
    printf("Informe o nome do novo treinador:\n");
    fgets(nome_treinador, sizeof(nome_treinador), stdin);
    nome_treinador[strcspn(nome_treinador, "\n")] = '\0';

    // Criação (pontos iniciam em 0 por padrão)
    controle = criar_treinador(nome_treinador); 
    
    if (controle == 1) {
        printf("Treinador criado com sucesso.\n");
    } else {
        printf("Falha ao criar treinador.\n");
    }
}

void menu_listar_treinador(){
    limpar_tela();
    listar_treinador();
}

void menu_atualizar_treinador(){
    int id_att;
    int opcao;

    limpar_tela();
    printf("========ATUALIZAR TREINADOR========\n");
    listar_treinador();
    
    printf("Digite o ID do treinador a ser atualizado:\n");
    if (scanf("%d", &id_att) != 1) { limpar_buffer(); return; }
	limpar_buffer();
    
    treinador *t = obter_treinador(id_att);
    if (t == NULL) {
        printf("ERRO: Treinador ID %d não encontrado.\n", id_att);
        return;
    }
    
    do {
        limpar_tela();
        exibir_treinador(id_att);
        
        printf("\n--- O QUE DESEJA MODIFICAR? ---\n");
        printf("1. Nome\n2. Pontos\n3. ID da Equipe Ativa\n0. Sair\n");
        
        if (scanf("%d", &opcao) != 1) { limpar_buffer(); continue; }
        limpar_buffer();
        
        if (opcao == 0) break;
        
        atualizar_treinador(id_att, opcao);
        pausar();
        
    } while (opcao != 0);
}

void menu_deletar_treinador(){
    int id_del;
    limpar_tela();
    printf("========DELETAR TREINADOR========\n");
    listar_treinador();
    
	printf("Digite o ID do treinador a ser DELETADO:\n");
	if (scanf("%d", &id_del) != 1) { limpar_buffer(); return; }
	limpar_buffer();
    
    deletar_treinador(id_del);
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
		printf("1. Informe o nome da nova ação (29 caracteres):\n");
		fgets(nova_acao_nome, sizeof(nova_acao_nome), stdin);
		nova_acao_nome[strcspn(nova_acao_nome, "\n")] = '\0';
		limpar_buffer();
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

// -------------------------------------------
//[OPÇÃO 6] MENU ESTATÍSTICAS
// -------------------------------------------

void menu_estatistica(){
	int opcao = -1;
	do{
		limpar_tela();
		printf("========MENU ESTATÍSTICAS GLOBAIS========\n");
		printf("1. Exibir estatísticas globais\n");
		printf("2. Limpar todas as estatísticas\n"); //
		printf("0. Voltar ao menu principal\n");

		if (scanf("%d", &opcao) != 1) { limpar_buffer(); continue; }
		limpar_buffer();
		
		switch (opcao){
			case 1:
				limpar_tela();
				exibir_estatistica(); 
			break;
			case 2:
				limpar_estatistica(); // Limpeza Total
			break;
			case 0:
				printf("Saindo...\n");
			break;
			default:
				printf("Opção inválida! Tente novamente!\n"); pausar(); continue;
		}
        if (opcao != 0) pausar();
	} while(opcao != 0);
}

//[OPÇÃO 7] MENU RANKING

void menu_ranking(){
	int opcao = -1;
	do{
		limpar_tela();
		printf("========MENU RANKING / LEADERBOARD========\n");
		printf("1. Exibir Ranking Atual\n");
		printf("2. Limpar Ranking (Reset)\n"); 
		printf("0. Voltar ao menu principal\n");

		if (scanf("%d", &opcao) != 1) { limpar_buffer(); continue; }
		limpar_buffer();
		
		switch (opcao){
			case 1:
				limpar_tela();
				exibir_ranking(); 
			break;
			case 2:
				limpar_ranking();
			break;
			case 0:
				printf("Saindo...\n");
			break;
			default:
				printf("Opção inválida! Tente novamente!\n"); pausar(); continue;
		}
        if (opcao != 0) pausar();
	} while(opcao != 0);
}

