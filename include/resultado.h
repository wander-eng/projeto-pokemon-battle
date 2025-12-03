#ifndef RESULTADO_H
#define RESULTADO_H
#define MAX_RESULTADO 1000 // Máximo de resultados para registro

#include "utils.h"
#include "batalha.h"
#include "equipe.h"

typedef struct resultado {
    int id_resultado;                    
    int batalha_id;           
    int vencedor_id;          
    int perdedor_id;          
    int total_turnos;         
    int pontos_ganhos;
} resultado;

extern resultado resultados[MAX_RESULTADO];
extern int resultados_tam;

// FUNÇÕES CRUD/LOG
void criar_resultado(batalha *b); 

// FUNÇÕES AUXILIARES
void set_proximo_id_resultado(int novo_id);
resultado* obter_resultado(int id_resultado);

#endif
