//pokedex.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "acao.h"
#include "pokedex.h"
#include "utils.h"

pokedex pokedex_catalogo[MAX_POKEDEX];//Declaração do vetor global estático
int pokedex_tam = 0;//Representa o tamanho atual do vetor global e o indice atual
static int proximo_id_pokedex = 1; //Variável para evitar repetição de ids


//FUNÇÕES CRUD
// Adiciona nova especie ao jogo | retorna 1 se sucesso e 0 se falhou
int criar_pokedex(char* nome, int hp_base, int sp_base, int atk_base, int def_base, int vel_base, int acao_id[4]){
	//verificar se há espaço no vetor de especies
	if (pokedex_tam >= MAX_POKEDEX){
		printf("ERRO: Limite máximo da pokedex atingido.\n");
	return 0;
	}
	//verificar se o nome é válido
	if (nome == NULL || strlen(nome) == 0) {
        printf("Nome inválido.\n");
    return 0;
    }
    //verifica se os valores numericos são negativos
    if (hp_base < 0 || sp_base < 0 || atk_base < 0 || def_base < 0 || vel_base < 0) {
        printf("Valores negativos não permitidos.\n");
 	return 0;
    }
    
    pokedex nova;
    nova.id_pokedex = proximo_id_pokedex;
    strncpy(nova.nome, nome, sizeof(nova.nome) - 1);
	nova.nome[sizeof(nova.nome) - 1] = '\0';
    nova.hp_base = hp_base;
    nova.sp_base = sp_base;
    nova.atk_base = atk_base;    
    nova.def_base = def_base;
    nova.vel_base = vel_base;
	for (int i = 0; i < 4; i++) {
	    nova.acao_id[i] = acao_id[i];
	}// ao inves de fazer a escolha das 4 ações aqui, ele ja recebe do menu o vetor com as ações escolhidas.
	
    /*listar_acao();
    printf("Escolha as quatro ações do novo pokemon:\n");
    int i;
    for(i=0;i<4;i++){
    	printf("ID da %da ação:\n");
    	scanf("%d",&nova.acao_id[i]);
    	limpar_buffer();
	} isso vai no menu*/    
	
    pokedex_catalogo[pokedex_tam] = nova;
    proximo_id_pokedex++;
    pokedex_tam++;
    
    printf("Pokemon '%s' criado!\n", nome);
    return 1;
}
// Exibe todas os pokemons na pokedex
void listar_pokedex(){
	//verificação de vetor vazio
    if (pokedex_tam == 0) {
        printf("Nenhum pokemon cadastrado.\n");
        return;
    }
        //listagem dos pokemons, com quebra de linha para melhor visualização
	printf("\n========== POKEDEX CADASTRADA ==========\n");
    for (int i = 0; i < pokedex_tam; i++) {
        printf("\n[ID %d] %s\n", pokedex_catalogo[i].id_pokedex, pokedex_catalogo[i].nome);
        printf("  HP: %d | SP: %d | ATK: %d | DEF: %d | VEL: %d\n",
            pokedex_catalogo[i].hp_base,
            pokedex_catalogo[i].sp_base,
            pokedex_catalogo[i].atk_base,
            pokedex_catalogo[i].def_base,
            pokedex_catalogo[i].vel_base);
        printf("  Ações: ");
        for (int j = 0; j < 4; j++) {
            acao* act = obter_acao(pokedex_catalogo[i].acao_id[j]);
            if (act != NULL) {
                printf("%s", act->nome);
            } else {
                printf("N/A");
            }
            if (j < 3) printf(", ");
        }
        printf("\n");
    }
    printf("\n");
}

// Recebe do menu o id da especie e qual a alteração que o usuário quer realizar (opção)
void atualizar_pokedex(int id_pokedex,int opcao){
	int sucesso=0;
	pokedex* atualizador = obter_pokedex(id_pokedex); //aqui eu crio um ponteiro apontando para a especie a ser atualizada
	if (atualizador == NULL) {
        exibir_erro("Pokemon nao encontrado!\n");
        pausar();
        return;
    }
	while(sucesso==0){ //loop para reiniciar (com o continue) caso o usuário erre na atualização do campo.
		switch (opcao){
			case 1: { // Alterar nome
	            char novo_nome[30];
	            printf("Digite o novo nome (atual: %s):\n",atualizador->nome);
	            fgets(novo_nome, sizeof(novo_nome), stdin);
	            novo_nome[strcspn(novo_nome, "\n")] = '\0';
	            if (strlen(novo_nome) > 0) {
	                strcpy(atualizador->nome, novo_nome);
	                printf("Nome alterado para: %s\n", atualizador->nome);
	            }else{
	                printf("Nome nao pode ser vazio.\n");
	                continue; //reinicia o while
	            }
	            break;//encerra case 1
			}
			case 2:
			case 3:
			case 4:
			case 5:
			case 6: {
	            int novo_valor;
	            const char* campo_nome[] = {"id", "Nome", "HP Base", "SP Base", "ATK Base", "DEF Base", "VEL Base", "Ações"}; //vetor de ponteiros que apontam para cada uma dessas strings
	            int* campo_at; //ponteiro para o campo a ser atualizado.
	            //definindo o endereço apontado por campo_at:
	            if (opcao == 2){
	            	campo_at = &atualizador->hp_base;
				}else if(opcao == 3){
					campo_at = &atualizador->sp_base;
				}else if(opcao == 4){
					campo_at = &atualizador->atk_base;
				}else if(opcao == 5){
					campo_at = &atualizador->def_base;	
				}else if(opcao == 6){
					campo_at = &atualizador->vel_base;
				}
				//lendo o valor a ser atualizado:
				printf("Digite o novo %s (atual: %d):\n", campo_nome[opcao], *campo_at);
				if (scanf("%d", &novo_valor) == 1 && novo_valor >= 0) {
				//Se conseguiu ler E valor >= 0 então sucesso
					*campo_at = novo_valor;
					printf("Atualizado com sucesso!\n");
					limpar_buffer();
					break;
				} else {
				// Senão é erro e tem que tentar de novo (continue)
					printf("Entrada invalida ou valor negativo!\n");
					limpar_buffer();
					continue;
				}				
			}
			case 7:{
				printf("\n--- ATUALIZAR AÇÕES PARA %s ---\n", atualizador->nome);
        		listar_acao(); // Lista as ações disponíveis
				
				int escolha;
        		int i;
				
				for (i = 0; i < 4; i++) {
					acao* att = obter_acao(atualizador->acao_id[i]);
					const char* nome_acao;
					if (att != NULL) {
					    nome_acao = att->nome;
					} else {
					    nome_acao = "N/A";
					}
					printf("Ação %d (Atual: %d - %s). Informe o ID da ação substituta:\n", i+1, atualizador->acao_id[i], nome_acao);
					if (scanf("%d", &escolha) == 1){
						if(obter_acao(escolha) != NULL){
							atualizador->acao_id[i] = escolha;
							printf("Ação %d atualizada para ID %d\n",i+1,escolha);
						}else{
							printf("ERRO: ID de ação não encontrado. Mantendo ID antigo.\n");
						}	
						limpar_buffer();
					}else{
					printf("Entrada invalida, mantendo ID antigo.\n");
					limpar_buffer();
					}
				}
				break;
			}
        	default:{
	            // Este caso não deve ser atingido se o menu for bem controlado. Mas por precaução:
	            printf("ERRO INTERNO: Opção de atualização inválida.\n");
	            break;
        	}
		}	
		sucesso=1; //quando chega aqui, o loop do while pode fechar.
	}
}
	       
// Remove ação do jogo | Retorna: 1=sucesso, 0=não encontrado
int deletar_pokedex(int id_pokedex) {
    for (int i = 0; i < pokedex_tam; i++) {
        if (pokedex_catalogo[i].id_pokedex == id_pokedex) {
            for (int j = i; j < pokedex_tam - 1; j++) {
                pokedex_catalogo[j] = pokedex_catalogo[j + 1];
            }
            pokedex_tam--;
            printf("Pokemon deletado com sucesso do catalogo!\n");
            return 1;
        }
    }
    printf("ERRO: Pokemon não encontrado!\n");
    return 0;
}

//FUNÇÕES AUXILIARES
//Buscar ação por id (recebe id e retorna o endereço da ação associada ao id)
pokedex* obter_pokedex(int id_pokedex) {
    for (int i = 0; i < pokedex_tam; i++) {
        if (pokedex_catalogo[i].id_pokedex == id_pokedex) {
            return &pokedex_catalogo[i];
        }
    }
    return NULL;
}
//Exibir detalhes da pokedex (recebe id e exibe detalhes da especie associada a esse id)

void exibir_pokedex(int id_pokedex) {
	
	//Criar um ponteiro apontando para o endereço da struct com o id informado
    pokedex* pokedex_ponteiro = obter_pokedex(id_pokedex);
    //verificar se está vazio
    if (pokedex_ponteiro == NULL) {
        printf("Especie não encontrada!\n");
        return;
    }
    //Exibição de detalhes da especie. Cada "pokedex_ponteiro->campo" retorna o conteúdo da struct apontada.
    printf("\n========== DETALHES DA ESPÉCIE ==========\n");
    printf("ID: %d\n", pokedex_ponteiro->id_pokedex);
    printf("Nome: %s\n", pokedex_ponteiro->nome);
    printf("HP Base: %d\n", pokedex_ponteiro->hp_base);
    printf("SP Base: %d\n", pokedex_ponteiro->sp_base);
    printf("ATK Base: %d\n", pokedex_ponteiro->atk_base);
    printf("DEF Base: %d\n", pokedex_ponteiro->def_base);
    printf("VEL Base: %d\n", pokedex_ponteiro->vel_base);
    printf("\n");
}

//Função para atualizar proximo_id_pokedex em persistencia.c

void set_proximo_id_pokedex(int novo_id) {
    proximo_id_pokedex = novo_id;
}
