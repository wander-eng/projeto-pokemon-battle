//acao.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "acao.h"

acao acoes[MAX_ACAO];//Declaração do vetor global estático
int acoes_tam = 0; //Representa o tamanho atual do vetor global
static int proximo_id_acao = 1; //Variável para evitar repetição de ids


//FUNÇÕES CRUD
// Adiciona nova ação ao jogo | retorna 1 se sucesso e 0 se falhou
int criar_acao(char* nome, int poder, int custo_sp, int preco){
	//verificar se há espaço no vetor de acoes
	if (acoes_tam >= MAX_ACAO){
		printf("ERRO: Limite máximo de ações atingido.\n");
	return 0;
	}
	//verificar se o nome é válido
	if (nome == NULL || strlen(nome) == 0) {
        printf("Nome inválido.\n");
    return 0;
    }
    //verifica se os valores numericos são negativos
    if (poder < 0 || custo_sp < 0 || preco < 0) {
        printf("Valores negativos não permitidos.\n");
 	return 0;
    }
    
    acao nova;
    nova.id_acao = proximo_id_acao;
    strcpy(nova.nome, nome);
    nova.poder = poder;
    nova.custo_sp = custo_sp;
    nova.preco = preco;
    
    acoes[acoes_tam] = nova;
    proximo_id_acao++;
    acoes_tam++;
    
    printf("Acao '%s' criada!\n", nome);
    return 1;
}
// Exibe todas as ações disponíveis
void listar_acao(){
	//verificação de vetor vazio
    if (acoes_tam == 0) {
        printf("Nenhuma ação cadastrada.\n");
        return;
    }
    //listagem das ações, com formatação justificada
    printf("\n========== AÇÕES DISPONÍVEIS ==========\n");
    printf("%-5s | %-20s | %-8s | %-10s | %-8s\n", 
           "ID", "Nome", "Poder", "Custo SP", "Preço");
    printf("------|----------------------|----------|------------|--------\n");
    
    for (int i = 0; i < acoes_tam; i++) {
        printf("%-5d | %-20s | %-8d | %-10d | %-8d\n",
               acoes[i].id_acao,
               acoes[i].nome,
               acoes[i].poder,
               acoes[i].custo_sp,
               acoes[i].preco);
    }
    printf("\n");
}

// Recebe do menu o id da ação e qual a alteração que o usuário quer realizar (opção)
void atualizar_acao(int id_acao,int opcao){
	acao* atualizador = obter_acao(id_acao); //aqui eu crio um ponteiro apontando para a ação a ser atualizada
	if (atualizador == NULL) {
        exibir_erro("Acao nao encontrada!");
        pausar();
        return;
    }
	while(1){ //loop para reiniciar (com o continue) caso o usuário erre na atualização do campo.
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
			case 4: { //Alterar poder, custo_sp ou preco:
	            int novo_valor;
	            const char* campo_nome[] = {"id", "Nome", "Poder", "Custo SP", "Preco"}; //vetor de ponteiros que apontam para cada uma dessas strings
	            int* campo_at; //ponteiro para o campo a ser atualizado.
	            //definindo o endereço apontado por campo_at:
	            if (opcao == 2){
	            	campo_at = &atualizador->poder;
				}else if(opcao == 3){
					campo_at = &atualizador->custo_sp;
				}else{
					campo_at = &atualizador->preco;
				}
				//lendo o valor a ser atualizado:
				printf("Digite o novo %s (atual: %s):\n", campo_nome[opcao], atualizador->nome);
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
        	default:{
	            // Este caso não deve ser atingido se o menu for bem controlado. Mas por precaução:
	            printf("ERRO INTERNO: Opção de atualização inválida.\n");
	            break;
        	}
		}	
	break;//encerra o loop while(1)
	}
}        
// Remove ação do jogo | Retorna: 1=sucesso, 0=não encontrado
int deletar_acao(int id_acao) {
    for (int i = 0; i < acoes_tam; i++) {
        if (acoes[i].id_acao == id_acao) {
            for (int j = i; j < acoes_tam - 1; j++) {
                acoes[j] = acoes[j + 1];
            }
            acoes_tam--;
            printf("Ação deletada com sucesso!\n");
            return 1;
        }
    }
    printf("ERRO: Ação não encontrada!\n");
    return 0;
}

//FUNÇÕES AUXILIARES
//Buscar ação por id (recebe id e retorna o endereço da ação associada ao id)
acao* obter_acao(int id_acao) {
    for (int i = 0; i < acoes_tam; i++) {
        if (acoes[i].id_acao == id_acao) {
            return &acoes[i];
        }
    }
    return NULL;
}
//Exibir detalhes da ação (recebe id e exibe detalhes da ação associada a esse id

void exibir_acao(int id_acao) {
	
	//Criar um ponteiro apontando para o endereço da struct com o id informado
    acao* acao_ponteiro = obter_acao(id_acao);
    //verificar se está vazio
    if (acao_ponteiro == NULL) {
        printf("Ação não encontrada!\n");
        return;
    }
    //Exibição de detalhes da ação. Cada "acao->campo" acessa o conteúdo da struct apontada.
    printf("\n========== DETALHES DA AÇÃO ==========\n");
    printf("ID: %d\n", acao_ponteiro->id_acao);
    printf("Nome: %s\n", acao_ponteiro->nome);
    printf("Poder: %d\n", acao_ponteiro->poder);
    printf("Custo SP: %d\n", acao_ponteiro->custo_sp);
    printf("Preço: %d pontos\n", acao_ponteiro->preco);
    printf("\n");
}

//Função para atualizar proximo_id_acao em persistencia.c

void set_proximo_id_acao(int novo_id) {
    proximo_id_acao = novo_id;
}
