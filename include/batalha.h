//batalha.h
#ifndef BATALHA_H
#define BATALHA_H
#define MAX_BATALHA 1000
#include "utils.h"
#include "pokemon.h"   
#include "acao.h"      
#include "equipe.h"

typedef struct batalha{
    int id_batalha;                       // ID único (começa em 1)
    int equipe1_id;              // ID da equipe 1
    int equipe2_id;              // ID da equipe 2
    int pokemon_ativo_eq1;       // id do pokemon ativo
    int pokemon_ativo_eq2;       
    int pokemons_derrotados_eq1; // Contador de derrotas equipe 1
    int pokemons_derrotados_eq2; // Contador de derrotas equipe 2
    int turnos_total;            // Total de turnos jogados
    int status;                  // 0=em andamento, 1=finalizada
    int vencedor_id;             // ID da equipe vencedora (0=empate/andamento)
}batalha;

// avisando que existe a Variável Global no código fonte batalha.c)
extern batalha batalha_catalogo[MAX_BATALHA];
extern int batalha_tam;

int iniciar_batalha(int equipe_a_id, int equipe_b_id); //Cria uma nova instancia de batalha. Defino o id das equipes em batalha, status = 0 (em andamento).
int perguntar_pokemon(int id_equipe); //Chamada no começo da batalha e também toda vez que um pokemon desmaiar. Pergunta ao usuário qual será o pokemon ativo e depois atualiza os campos pokemon_ativo_eq da equipe.
int calcular_dano(pokemon *atacante, acao *acao_usada, pokemon *defensor);  //Calcula o dano usando o poder da açãoe o atk do atacante e subtrai da defesa do defensor.
int perguntar_acao(int id_pokemon_ativo);//função para perguntar a ação a ser usada de um pokemon e depois do outro. Ela tem como retorno o id da ação usada. Com isso posso chamar obter_acao posteriormente para obter um ponteiro para a respectiva ação.
int definir_ordem(int id_pokemon_eq1, int id_pokemon_eq2); //Função para comparar vel dos pokemons e definir a ordem de ação. Retorna 1 ou 2.
void verificar_nocaute(batalha *batalha_atual, pokemon *pkm_instancia, int num_equipe); //Verificação se SP ou HP de pokemon_ativo são <=0; Caso sim, pokemons_derrotados_eq++ e pokemon->vivo = 0 e, além disso, se pokemons_derrotados_eq<3 pedir substituto (menu_trocar_pokemon) senão  a batalha termina.
void executar_turno_completo(batalha *batalha_atual); //Função para encapsular todo o processo da batalha
void executar_batalha(batalha *batalha_atual); //chama executar_turno_completo e contém o loop que verifica se ainda há pokemons aptos a batalhar.
void encerrar_batalha(batalha *batalha_atual); //Iniciado se uma das equipes tiver pokemons_derrotados_eq = 3. Define Batalha.status = 1 e vencedor_id = equipe vencedora. Além disso reseta os stats de pokemons para o base (numeros vindos da pokedex)

//FUNÇÕES AUXILIARES:
batalha* obter_batalha(int id_batalha);
void listar_batalhas();
void aplicar_acao(batalha *batalha_atual, pokemon *atacante, pokemon *defensor, int acao_id, int num_equipe_atacante, int *dano_registro);
void set_proximo_id_batalha(int novo_id);
#endif
