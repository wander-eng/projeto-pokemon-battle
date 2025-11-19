//acao.h
#ifndef ACAO_H
#define ACAO_H
#define MAX_ACAO 100

typedef struct acao {
    int id_acao;
    char nome[30];
    int poder; 
    int custo_sp;
    int preco;//preco em pontos para aquisicao da acao; 
} acao;

// avisando que existe a Variável Global no código fonte
extern acao acoes[MAX_ACAO];
extern int acoes_tam;

int criar_acao(char* nome, int poder, int custo_sp, int preco)                      // Adiciona nova ação ao jogo
void listar_acoes();                                  // Exibe todas as ações disponíveis
int atualizar_acao(int id_acao, Acao dados);         // Atualiza dados de uma ação | Retorna: 1=sucesso, 0=não encontrado
int deletar_acao(int id_acao);                       // Remove ação do jogo | Retorna: 1=sucesso, 0=não encontrado
void set_proximo_id(int novo_id);                    //função para atualizar o proximo_id (importante para criar_acao())
#endif
