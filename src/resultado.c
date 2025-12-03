#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "resultado.h"
#include "batalha.h"
#include "equipe.h"
#include "turno.h"
#include "treinador.h"
#include "utils.h"


resultado resultados[MAX_RESULTADO];
int resultados_tam = 0;
static int proximo_id_resultado = 1; 


// Funções CRUD/Log
void set_proximo_id_resultado(int novo_id){
    proximo_id_resultado = novo_id;
}

resultado* obter_resultado(int id_resultado) {
    for (int i = 0; i < resultados_tam; i++) {
        if (resultados[i].id_resultado == id_resultado) {
            return &resultados[i];
        }
    }
    return NULL;
}

// ?? FUNÇÃO PRINCIPAL: CRIA E CALCULA O REGISTRO DE RESULTADO
void criar_resultado(batalha *b) {
    
    if (b == NULL || b->status != 1) {
        printf("ERRO: Batalha ID %d não encontrada ou não finalizada.\n", b->id_batalha);
        return;
    }
    if (b->vencedor_id == 0) {
        printf("AVISO: Batalha ID %d nao teve vencedor claro (EMPATE ou ERRO).\n", b->id_batalha);
        return;
    }
    if (resultados_tam >= MAX_RESULTADO) {
        printf("ERRO: Limite máximo de resultados atingido.\n");
        return;
    }

    // Identifica o vencedor e perdedor
    int vencedor_id = b->vencedor_id;
    int perdedor_id = (b->equipe1_id == vencedor_id) ? b->equipe2_id : b->equipe1_id;
    
    // 1. CALCULAR DANO TOTAL (Ainda é necessário para estatísticas)
    int total_dano_vencedor = 0;
    
    for (int i = 0; i < turnos_tam; i++) {
        turno *t = &log_turnos[i];
        
        if (t->batalha_id == b->id_batalha) {
            // Se o Pkm1 (Equipe 1) venceu
            if (b->equipe1_id == vencedor_id) {
                total_dano_vencedor += t->dano_causado_p1;
            } 
            // Se o Pkm2 (Equipe 2) venceu
            else if (b->equipe2_id == vencedor_id) {
                total_dano_vencedor += t->dano_causado_p2;
            }
        }
    }
    
    // 2. REGRA DE PONTUAÇÃO: 100 * (1 + turnos/10)
    const int PONTOS_BASE = 100;
    int pontos_ganhos = PONTOS_BASE * (1 + b->turnos_total / 10); // Fórmula proposta

    // 3. CRIAÇÃO DO REGISTRO
    resultado novo_registro = {0};
    novo_registro.id_resultado = proximo_id_resultado;
    novo_registro.batalha_id = b->id_batalha;
    novo_registro.vencedor_id = vencedor_id;
    novo_registro.perdedor_id = perdedor_id;
    novo_registro.total_turnos = b->turnos_total;
    // novo_registro.total_dano = total_dano_vencedor; // REMOVIDO DA STRUCT
    novo_registro.pontos_ganhos = pontos_ganhos;

    resultados[resultados_tam] = novo_registro;
    proximo_id_resultado++;
    resultados_tam++;
    
    printf("\n==== REGISTRO DE RESULTADO CRIADO (ID %d) ====\n", novo_registro.id_resultado);
    
    // 4. ATUALIZAÇÃO DO TREINADOR VENCEDOR (Dados permanentes)
    equipe *eq_vencedora = obter_equipe(vencedor_id);
    if (eq_vencedora != NULL) {
        treinador *t_vencedor = obter_treinador(eq_vencedora->id_treinador);
        if (t_vencedor != NULL) {
            t_vencedor->pontos += pontos_ganhos;
            printf("Treinador %s ganhou %d pontos! Total: %d.\n", t_vencedor->nome, pontos_ganhos, t_vencedor->pontos);
        }
    }

    // 5. CHAMA FUNÇÕES DE ATUALIZAÇÃO DE RANKING/ESTATÍSTICAS
    // Nota: Passamos o dano_total separado para a Estatística, pois o campo foi removido do Resultado.
    atualizar_estatisticas(&novo_registro, total_dano_vencedor); 
    atualizar_ranking(&novo_registro); 
}
