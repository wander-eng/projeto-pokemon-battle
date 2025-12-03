//turno.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "turno.h"
#include "pokemon.h"
#include "acao.h"
#include "pokedex.h"
#include "utils.h"

turno log_turnos[MAX_TURNO];
int turnos_tam = 0;
static int proximo_id_turno = 1;


void registrar_turno(int batalha_id, int numero, int p1_id, int p2_id, int acao1, int acao2, int dano1, int dano2, int ordem, int hp1_pos, int hp2_pos) {
    if (turnos_tam >= MAX_TURNO) {
        printf("ERRO DE LOG: Limite máximo de turnos atingido. Não foi possível registrar.\n");
        return;
    }

    turno novo_registro = {0};
    
    novo_registro.turno_id = proximo_id_turno;
    novo_registro.batalha_id = batalha_id;
    novo_registro.numero = numero;
    novo_registro.pokemon1_id = p1_id;
    novo_registro.pokemon2_id = p2_id;
    novo_registro.acao1_id = acao1;
    novo_registro.acao2_id = acao2;
    novo_registro.dano_causado_p1 = dano1;
    novo_registro.dano_causado_p2 = dano2;
    novo_registro.primeiro_agir = ordem;
    novo_registro.hp1_pos = hp1_pos;
    novo_registro.hp2_pos = hp2_pos;

    log_turnos[turnos_tam] = novo_registro;
    proximo_id_turno++;
    turnos_tam++;
}

// Função para listar o histórico de uma única batalha (para menu_historico_batalha)
void listar_turnos_batalha(int batalha_id) {
    printf("\n================ HISTÓRICO DA BATALHA ID %d ================\n", batalha_id);
    int encontrado = 0;

    for (int i = 0; i < turnos_tam; i++) {
        if (log_turnos[i].batalha_id == batalha_id) {
            encontrado = 1;
            
            turno *t = &log_turnos[i];
            
            // Obter nomes para exibição
            pokemon *p1 = obter_pokemon(t->pokemon1_id);
            pokemon *p2 = obter_pokemon(t->pokemon2_id);
            
            // Note: Idealmente, você chamaria obter_pokedex aqui para o nome
            
            const char *nome_p1 = (p1 != NULL) ? "Pokemon 1" : "N/A"; 
            const char *nome_p2 = (p2 != NULL) ? "Pokemon 2" : "N/A";
            
            printf("[TURNO %d] (ID Global: %d)\n", t->numero, t->turno_id);
            printf("  > Atacaram: %s (Ação %d) vs %s (Ação %d)\n", nome_p1, t->acao1_id, nome_p2, t->acao2_id);
            printf("  > Dano P1->P2: %d | Dano P2->P1: %d\n", t->dano_causado_p1, t->dano_causado_p2);
            printf("  > HP Final: P1 (%d) | P2 (%d)\n", t->hp1_pos, t->hp2_pos);
            printf("-------------------------------------------------------------------\n");
        }
    }

    if (!encontrado) {
        printf("Nenhum registro de turno encontrado para a Batalha ID %d.\n", batalha_id);
    }
}


//Função para atualizar proximo id em persistencia.c

void set_proximo_id_turno(int novo_id) {
    proximo_id_turno = novo_id;
}
