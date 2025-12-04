//turno.h

#ifndef TURNO_H
#define TURNO_H
#define MAX_TURNO 5000
#include "utils.h"

typedef struct {
    int turno_id;                // ID único (começa em 1)
    int batalha_id;        // ID da batalha que pertence
    int numero;            // Número sequencial do turno (1º, 2º, 3º...). Reseta a cada id.
    int pokemon1_id;       // ID do pokemon da equipe 1
    int pokemon2_id;       // ID do pokemon da equipe 2
    int acao1_id;          // ID da ação usada pelo pokemon 1
    int acao2_id;          // ID da ação usada pelo pokemon 2
    int dano_causado_p1;   // Dano que P1 causou em P2
    int dano_causado_p2;   // Dano que P2 causou em P1
    int primeiro_agir;     // 1=P1 agiu primeiro, 2=P2 agiu primeiro
    int hp1_pos;           // HP do P1 após o turno
    int hp2_pos;           // HP do P2 após o turno
} turno;

// Global log array
extern turno log_turnos[MAX_TURNO];
extern int turnos_tam;

// Funções
void registrar_turno(int batalha_id, int numero, int p1_id, int p2_id, int acao1, int acao2, int dano1, int dano2, int ordem, int hp1_pos, int hp2_pos);
void listar_turnos_batalha(int batalha_id);
void set_proximo_id_turno(int novo_id);					//Função para trazer o próximo id usando o arquivo de persistência

#endif
