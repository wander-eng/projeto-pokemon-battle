//acao.h
#ifndef ACAO_H
#define ACAO_H
#define MAX_ACAO 100
#include "utils.h"

typedef struct acao {
    int id_acao;
    char nome[30];
    int poder; 
    int custo_sp;
    int preco;//preco em pontos para aquisicao da acao; 
} acao;

// avisando que existe a Variável Global no código fonte (acao.c)
extern acao acoes[MAX_ACAO];
extern int acoes_tam;

//FUNÇÕES CRUD:
int criar_acao(char* nome, int poder, int custo_sp, int preco);                    // Adiciona nova ação ao jogo
void listar_acao();                                  // Exibe todas as ações disponíveis
void atualizar_acao(int id_acao,int opcao);        // Atualiza dados de uma ação 
int deletar_acao(int id_acao);                       // Remove ação do jogo | Retorna: 1=sucesso, 0=não encontrado
//FUNÇÕES AUXILIARES:
acao* obter_acao(int id_acao);						//Obter um endereço de uma ação pelo seu id
void exibir_acao(int id_acao); 						//Exibir detalhes da ação (recebe id e exibe detalhes da ação associada a esse id)
void set_proximo_id_acao(int novo_id);					//Função para trazer o próximo id usando o arquivo de persistência (importante para criar_acao())

#endif
