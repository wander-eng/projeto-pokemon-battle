//acao.c
#include "acao.h"

//Declaração das Variáveis Globais
acao acoes[MAX_ACAO];
int acoes_tam = 0;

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
    
    Acao nova;
    nova.id_acao = acoes_tam + 1;
    strcpy(nova.nome, nome);
    nova.poder = poder;
    nova.custo_sp = custo_sp;
    nova.preco = preco;
    
    acoes[acoes_tam] = nova;
    acoes_tam++;
    
    printf("Ação '%s' criada!\n", nome);
    return 1;
}
// Exibe todas as ações disponíveis
void listar_acoes(){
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

}
// Atualiza dados de uma ação | Retorna: 1=sucesso, 0=não encontrado
int atualizar_acao(int id_acao, Acao dados){
//PENDENTE	
}        
// Remove ação do jogo | Retorna: 1=sucesso, 0=não encontrado
int deletar_acao(int id_acao) {
    for (int i = 0; i < acoes_tam; i++) {
        if (acoes[i].id_acao == id_acao) {
            for (int j = i; j < acoes_tam - 1; j++) {
                acoes[j] = acoes[j + 1];
            }
            acoes_tam--;
            printf("? Ação deletada com sucesso!\n");
            return 1;
        }
    }
    printf("ERRO: Ação não encontrada!\n");
    return 0;
}

//FUNÇÕES AUXILIARES

