#ifndef ESTATISTICA_H
#define ESTATISTICA_H
#define MAX_ESTATISTICA 1 

#include "utils.h"
#include "resultado.h" 


typedef struct estatistica {
    int id;                    
    int total_batalhas;       
    int total_turnos;         
    float media_turnos;       
    int maior_dano;         
    int id_melhor_equipe;     
} estatistica; 

extern estatistica estatistica_global; 

// FUNÇÕES
void atualizar_estatistica(resultado *res, int total_dano);
void exibir_estatistica();
void limpar_estatistica(); 
#endif
