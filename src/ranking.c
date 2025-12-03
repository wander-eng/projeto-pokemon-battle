#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ranking.h"
#include "resultado.h"
#include "equipe.h"

ranking ranking_catalogo[MAX_RANKING];
int ranking_tam = 0;
static int proximo_id_ranking = 1;

extern equipe* obter_equipe(int id_equipe);

void set_proximo_id_ranking(int novo_id){
    proximo_id_ranking = novo_id;
}

// Compara dois registros de ranking para ordenação (qsort)
int comparar_ranking(const void *a, const void *b) {
    ranking *rank_a = (ranking *)a;
    ranking *rank_b = (ranking *)b;

    // 1. CRITÉRIO PRINCIPAL: Pontos
    if (rank_a->pontos != rank_b->pontos) {
        return rank_b->pontos - rank_a->pontos; // Maior pontuação primeiro
    }

    // 2. CRITÉRIO DE DESEMPATE: Vitórias
    return rank_b->vitorias - rank_a->vitorias; // Mais vitórias primeiro
}

// Auxiliar para obter registro (CREATE IF NOT EXISTS)
ranking* obter_registro_ranking(int equipe_id) {
    // 1. Busca registro existente
    for (int i = 0; i < ranking_tam; i++) {
        if (ranking_catalogo[i].equipe_id == equipe_id) {
            return &ranking_catalogo[i];
        }
    }

    // 2. Se não existe, CRIA NOVO (se houver espaço)
    if (ranking_tam < MAX_RANKING) {
        equipe *eq = obter_equipe(equipe_id);
        if (eq == NULL) return NULL; // Equipe não existe
        
        ranking novo = {0};
        novo.id = proximo_id_ranking++;
        novo.equipe_id = equipe_id;
        strncpy(novo.nome_equipe, eq->nome, sizeof(novo.nome_equipe) - 1);
        novo.nome_equipe[sizeof(novo.nome_equipe) - 1] = '\0';
        
        ranking_catalogo[ranking_tam] = novo;
        ranking_tam++;
        return &ranking_catalogo[ranking_tam - 1];
    }
    return NULL;
}

// ?? FUNÇÃO PRINCIPAL: ATUALIZA O ESTADO DO RANKING
void atualizar_ranking(resultado *res) {
    if (res == NULL || res->vencedor_id == 0) return;

    // Função auxiliar interna para atualizar vitórias/derrotas/pontos
    void atualizar_registro_ranking(int id_eq, int vitoria, int pontos) {
        ranking *r = obter_registro_ranking(id_eq);
        
        if (r == NULL) {
            printf("AVISO: Equipe %d nao pode ser adicionada ao ranking.\n", id_eq);
            return;
        }

        r->pontos += pontos;
        
        if (vitoria) {
            r->vitorias++;
            r->sequencia_vitorias++;
        } else {
            r->derrotas++;
            r->sequencia_vitorias = 0;
        }
        
        // Recalcula aproveitamento
        if (r->vitorias + r->derrotas > 0) {
            r->aproveitamento = (float)r->vitorias / (r->vitorias + r->derrotas);
        } else {
            r->aproveitamento = 0.0f;
        }
    }
    
    // 1. Atualiza o Vencedor
    atualizar_registro_ranking(res->vencedor_id, 1, res->pontos_ganhos);
    // 2. Atualiza o Perdedor
    // Perdedores nao ganham pontos (o ultimo argumento é 0)
    atualizar_registro_ranking(res->perdedor_id, 0, 0); 
    
    printf("[Ranking] Pontos e estatísticas de vitórias/derrotas atualizados.\n");
}

// Exibe o Ranking (Ordena e Imprime)
void exibir_ranking() {
    if (ranking_tam == 0) {
        printf("Nenhum registro no Ranking para exibir.\n");
        return;
    }

    // 1. ORDENAÇÃO: Ordena o catálogo em memória
    qsort(ranking_catalogo, ranking_tam, sizeof(ranking), comparar_ranking);
    
    printf("\n================ LEADERBOARD OFICIAL =================\n");
    printf("%-5s | %-15s | %-8s | %-8s | %-10s\n", 
           "Rank", "Equipe", "Pontos", "Vitórias", "Seq. Vit.");
    printf("------|-----------------|----------|----------|------------\n");

    for (int i = 0; i < ranking_tam; i++) {
        ranking_catalogo[i].posicao = i + 1; // Atribui a posição atual
        
        printf("%-5d | %-15s | %-8d | %-8d | %-10d\n", 
               ranking_catalogo[i].posicao, 
               ranking_catalogo[i].nome_equipe,
               ranking_catalogo[i].pontos,
               ranking_catalogo[i].vitorias,
               ranking_catalogo[i].sequencia_vitorias);
    }
    printf("======================================================\n");
}

void limpar_ranking() {
    memset(ranking_catalogo, 0, sizeof(ranking) * MAX_RANKING);
    ranking_tam = 0;
    set_proximo_id_ranking(1);
    printf("Ranking completamente resetado.\n");
}
