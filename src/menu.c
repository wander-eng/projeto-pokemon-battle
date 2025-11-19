#include <string.h>




void menu_criar_acao() {
    char nome[30];
    int poder, custo_sp, preco;
    
    printf("\n========== CRIAR NOVA AÇÃO ==========\n");
    
    printf("Nome da ação: ");
    //scanf(" %29[^\n]", nome);
    fgets(nome, sizeof(nome), stdin);
	nome[strcspn(nome, "\n")] = '\0';
    
    printf("Poder: ");
    scanf("%d", &poder);
    
    printf("Custo SP: ");
    scanf("%d", &custo_sp);
    
    printf("Preço: ");
    scanf("%d", &preco);
    
    criar_acao(nome, poder, custo_sp, preco);
}
