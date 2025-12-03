#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estatistica.h"
#include "resultado.h"
#include "equipe.h"

// Variável global única para as estatísticas
estatistica estatistica_global = {0}; // ?? Nome da variável corrigido
extern equipe* obter_equipe(int id_equipe);

// ?? CORREÇÃO DE ASSINATURA: Nome da função e parâmetro ajustados
void atualizar_estatistica(resultado *res, int total_dano) {
    if (res == NULL) return;

    estatistica_global.total_batalhas++;
    estatistica_global.total_turnos += res->total_turnos;

    if (estatistica_global.total_batalhas > 0) {
        estatistica_global.media_turnos = (float)estatistica_global.total_turnos / estatistica_global.total_batalhas;
    }
    
    // Atualiza o maior dano registrado (total_dano é o valor que veio do resultado.c)
    if (total_dano > estatistica_global.maior_dano) {
        estatistica_global.maior_dano = total_dano;
         estatistica_global.id_melhor_equipe = res->vencedor_id; 
    }
    
    printf("\n[Estatísticas] Dados globais atualizados.\n");
}

void exibir_estatistica() { // ?? Nome da função corrigido
    equipe *eq_melhor = obter_equipe(estatistica_global.id_melhor_equipe);
    const char *melhor_nome = (eq_melhor != NULL) ? eq_melhor->nome : "N/A";
    
    printf("\n========= ESTATÍSTICAS GLOBAIS DO JOGO =========\n");
    printf("Total de Batalhas: %d\n", estatistica_global.total_batalhas);
    printf("Total de Turnos Jogados: %d\n", estatistica_global.total_turnos);
    printf("Média de Turnos por Batalha: %.2f\n", estatistica_global.media_turnos);
    printf("Maior Dano Vencedor Registrado: %d\n", estatistica_global.maior_dano);
    printf("Equipe Vencedora com Maior Dano: %s\n", melhor_nome);
    printf("==================================================\n");
}

void limpar_estatistica() { // ?? Nome da função corrigido
    memset(&estatistica_global, 0, sizeof(estatistica));
    printf("Estatísticas globais resetadas para zero.\n");
}
