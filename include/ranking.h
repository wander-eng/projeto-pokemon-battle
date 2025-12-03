#ifndef RANKING_H
#define RANKING_H
#define MAX_RANKING 100 

#include "utils.h"
#include "resultado.h"
#include "equipe.h"

// ESTRUTURA MANTIDA
typedef struct ranking {
    int id;                    
    int posicao;              
    int equipe_id;            
    char nome_equipe[50];     
    int pontos;               
    int vitorias;             
    int derrotas;             
    float aproveitamento;     
    int sequencia_vitorias;   
} ranking;

extern ranking ranking_catalogo[MAX_RANKING];
extern int ranking_tam;

// FUNÇÕES
void inicializar_ranking();
void atualizar_ranking(resultado *res);
void exibir_ranking();                   
void limpar_ranking(); 
ranking* obter_registro_ranking(int equipe_id); 
void set_proximo_id_ranking(int novo_id);

#endif
