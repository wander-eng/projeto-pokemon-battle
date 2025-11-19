#ifndef TURNO_H
#define TURNO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id_especie; //id do template de pokemon
    char nome[30]; //nome do pokemon
    int hp_base; //hp = vida
    int sp_base; //sp = estamina
    int atk_base; //atk = modificador de ataque
    int def_base; //def = modificador de defesa
    int vel_base; // define quem age primeiro
    int acao_ids[4]; //vetor de ações, sendo que a ação de descanso é comum a todos
} Pokedex;

typedef struct {
    int id_pokemon;//id do pokemon em si, usado na struct "Equipe"
    int id_especie;//id do pokemon na base de dados (Pokedex)
    int hp_atual; //hp da cópia do pokemon, usado na batalha
    int sp_atual; //sp da cópia do pokemon, usado na batalha
    int vivo; //1=ainda vivo 0= desmaiou
} Pokemon;

typedef struct {
    int id_acao; //id da ação;
    char nome[30]; // nome da ação;
    int poder; //dano base;
    int custo_sp;//custo gasto em sp
    int preco;//preco em pontos para aquisicao da acao; 
} Acao;

typedef struct {
    int id_equipe;//id da equipe;
    char nome[50];//nome da equipe;
    int pokemon_ids[3];//vetor com ids dos pokemons da equipe
    int id_treinador;//id do treinador
} Equipe;

typedef struct {
    int id_treinador;
    char nome[50]; //nome do treinador
    int pontos;//pontos utilizados para aquisição de ações
    int id_equipes[3];// vetor com o id das equipes treinadas por esse treinador
} Treinador;

typedef struct {
    int id;                       // ID único (começa em 1)
    int equipe1_id;              // ID da equipe 1
    int equipe2_id;              // ID da equipe 2
    int pokemon_ativo_eq1;       // Índice do pokemon ativo (0-2)
    int pokemon_ativo_eq2;       // Índice do pokemon ativo (0-2)
    int pokemons_derrotados_eq1; // Contador de derrotas equipe 1
    int pokemons_derrotados_eq2; // Contador de derrotas equipe 2
    int turnos_total;            // Total de turnos jogados
    int status;                  // 0=em andamento, 1=finalizada
    int vencedor_id;             // ID da equipe vencedora (0=empate/andamento)
} Batalha;

typedef struct {
    int id;                // ID único (começa em 1)
    int batalha_id;        // ID da batalha que pertence
    int numero;            // Número sequencial do turno (1º, 2º, 3º...)
    int pokemon1_id;       // ID do pokemon da equipe 1
    int pokemon2_id;       // ID do pokemon da equipe 2
    int acao1_id;          // ID da ação usada pelo pokemon 1
    int acao2_id;          // ID da ação usada pelo pokemon 2
    int dano_causado_p1;   // Dano que P1 causou em P2
    int dano_causado_p2;   // Dano que P2 causou em P1
    int primeiro_agir;     // 1=P1 agiu primeiro, 2=P2 agiu primeiro
    int hp1_pos;           // HP do P1 após o turno
    int hp2_pos;           // HP do P2 após o turno
    char descricao[200];   // Descrição narrativa do turno
} Turno;

typedef struct {
    int id_;                    // ID único do resultado
    int batalha_id;           // ID da batalha correspondente
    int vencedor_id;          // ID da equipe vencedora
    int perdedor_id;          // ID da equipe perdedora
    int total_turnos;         // Quantidade de turnos
    int total_dano;           // Dano total causado
    char mvp_pokemon[50];     // Nome do Pokemon destaque
    char duracao[10];         // Tempo de duração (MM:SS)
    int experiencia_ganha;    // XP distribuído
} Resultado;

typedef struct {
    int id;                    // ID único do registro
    int total_batalhas;       // Total de batalhas realizadas
    int total_turnos;         // Soma de todos os turnos
    float media_turnos;       // Média de turnos por batalha
    char pokemon_popular[50]; // Pokemon mais usado
    char acao_popular[50];    // Ação mais usada
    int maior_dano;           // Maior dano registrado
    char melhor_equipe[50];   // Equipe com mais vitórias
    char data_atualizacao[20]; // Última atualização
} Estatisticas;

typedef struct {
    int id;                    // ID único do registro
    int posicao;              // Posição no ranking (1º, 2º, etc)
    int equipe_id;            // ID da equipe
    char nome_equipe[50];     // Nome da equipe (redundância útil)
    int pontos;               // Pontuação total
    int vitorias;             // Total de vitórias
    int derrotas;             // Total de derrotas
    float aproveitamento;     // Percentual de vitórias
    int sequencia_vitorias;   // Vitórias consecutivas atual
} Ranking;

// Pokedex variável global (serve como catálogo dos pokemons base)
Pokedex Lista[200];

#endif
