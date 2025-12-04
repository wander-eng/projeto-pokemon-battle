//batalha.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "batalha.h"
#include "acao.h"
#include "pokedex.h"
#include "equipe.h"
#include "turno.h"
#include "utils.h"
#include "treinador.h"
#include "resultado.h"

#define CUSTO_SP_DESCANSO 0
#define RECUPEARACAO_SP_DESCANSO 50

batalha batalha_catalogo[MAX_BATALHA];
int batalha_tam;
static int proximo_id_batalha = 1; //Variável para evitar repetição de ids

int iniciar_batalha(int equipe_a_id, int equipe_b_id){
	batalha nova;
	nova.id_batalha=proximo_id_batalha;
	nova.equipe1_id=equipe_a_id;
	nova.equipe2_id=equipe_b_id;
	nova.status=0;//em andamento.
	nova.pokemons_derrotados_eq1=0;
	nova.pokemons_derrotados_eq2=0;
	nova.pokemon_ativo_eq1=perguntar_pokemon(equipe_a_id);
	nova.pokemon_ativo_eq2=perguntar_pokemon(equipe_b_id);
	nova.turnos_total=0;
	nova.vencedor_id=0;
	
	batalha_catalogo[batalha_tam] = nova;
	proximo_id_batalha++;
	batalha_tam++;
	
	return nova.id_batalha;
}

int perguntar_pokemon(int id_equipe){
	int i,op;
	equipe *equipe_ponteiro = obter_equipe(id_equipe);
	if (equipe_ponteiro == NULL) {
        printf("ERRO: Equipe ID %d não encontrada.\n", id_equipe);
        return -1;//não tem como continuar
    }
	treinador *treinador_ponteiro = obter_treinador(equipe_ponteiro->id_treinador);
	const char* nome_treinador;
	if (treinador_ponteiro != NULL) {
	    // Se a condição for VERDADEIRA o ponteiro não está vazio
	    nome_treinador = treinador_ponteiro->nome; 
	} else {
	    // Se a condição for FALSA (o ponteiro é NULL)
	    nome_treinador = "Desconhecido"; //placeholder
	}
	//Loop para listar pokemons da equipe informada
	printf("Lista de pokemons da equipe %s:\n",equipe_ponteiro->nome);
	for(int i = 0;i<3;i++){
		pokemon *pokemon_ponteiro = obter_pokemon(equipe_ponteiro->pokemon_id[i]);
		if (pokemon_ponteiro == NULL) {
            printf("%d. [Slot Vazio ou Inválido]\n", i + 1);
            continue; // Pula para o próximo Pokémon
        }
		pokedex *pokedex_ponteiro = obter_pokedex(pokemon_ponteiro->id_pokedex);
		const char* status;
		
		
		if (pokemon_ponteiro->vivo == 1) {
    		// Se a condição for VERDADEIRA (Pokémon está vivo)
    		status = ""; 
		} else {
    		// Se a condição for FALSA (Pokémon não está vivo)
    		status = " (NOCAUTEADO)";
		}
		
		if (pokedex_ponteiro != NULL) {
            printf("%d. %s%s\n", i + 1, pokedex_ponteiro->nome, status); //imprime por exemplo "1. Pikachu (NOCAUTEADO)"
        } else {
            // Caso raro: o Pokémon existe, mas o molde de Pokedex sumiu
            printf("%d. [ERRO de Dados]%s\n", i + 1, status); 
        }
	}
	//Loop de validação de escolha
	do{
		printf("\nTreinador %s, escolha um pokemon para entrar na batalha:\n", nome_treinador);
		// 1. Leitura e Limpeza
		if (scanf("%d", &op) != 1) {
            printf("Entrada inválida. Tente novamente.\n");
            limpar_buffer();
            continue;//força a repetição
		}	
		limpar_buffer();
		//Validação de faixa de escolha
		if(op<1 || op>3){
			printf("Escolha inválida. Por favor, escolha um número entre 1 e 3.\n");
            continue;
		}
		//Validação de status do pokemon (está vazio ou nocauteado?)
		int id_escolhido = equipe_ponteiro->pokemon_id[op-1];
		pokemon *pokemon_escolhido = obter_pokemon(id_escolhido);
		if (pokemon_escolhido == NULL) {
			// Não pode escolher um slot vazio ou inválido
			printf("ERRO: O slot %d está vazio ou é inválido. Tente outro.\n", op);
			continue;
		} else if (pokemon_escolhido->vivo == 0){
			// Não pode escolher um Pokémon nocauteado
			printf("ERRO: Este Pokémon está nocauteado. Escolha outro.\n");
			continue;
		} else {
			// SUCESSO! Sai do loop.
			return id_escolhido; // Retorna o ID da instância de pokemon
		}
	}while(1);
}

int definir_ordem(int id_pokemon_eq1, int id_pokemon_eq2){
	pokemon *ponteiro_pokemon1 = obter_pokemon(id_pokemon_eq1);
	pokemon *ponteiro_pokemon2 = obter_pokemon(id_pokemon_eq2);
	pokedex *ponteiro_pokedex1 = obter_pokedex(ponteiro_pokemon1->id_pokedex);	
	pokedex *ponteiro_pokedex2 = obter_pokedex(ponteiro_pokemon2->id_pokedex);
	
	// Checagem de segurança (Se o molde não existe, retorna erro)
    if (ponteiro_pokedex1 == NULL || ponteiro_pokedex2 == NULL) {
        printf("ERRO: Templete Pokedex ausente para cálculo de Velocidade.\n");
        return 1; 
    }
    
    int vel_p1 = ponteiro_pokedex1->vel_base;
    int vel_p2 = ponteiro_pokedex2->vel_base;
    
    //Comparação de Velocidade
    if (vel_p1 > vel_p2) {
        return 1; // 1 é mais rápido
    } 
    else if (vel_p2 > vel_p1) {
        return 2; // 2 é mais rápido
    } 
    else {
        // Desempate: Se houver empate, o Pokémon da Equipe 1 age primeiro.
        return 1; 
    }
}


int perguntar_acao(int id_pokemon_ativo){
	int i,op;
	pokemon *ponteiro_pokemon = obter_pokemon(id_pokemon_ativo);
	if (ponteiro_pokemon == NULL) {
		printf("ERRO: Pokémon ativo ID %d não encontrado.\n", id_pokemon_ativo);
		return -1; // Sinaliza erro e encerra, pois não dá para continuar.
	}
	pokedex *ponteiro_pokedex = obter_pokedex(ponteiro_pokemon->id_pokedex);
	if (ponteiro_pokedex == NULL) {
		printf("ERRO: Molde Pokedex para ID %d não encontrado.\n", ponteiro_pokemon->id_pokedex);
		return -1; // Sinaliza erro e encerra
	}
	printf("Qual será a ação utilizada pelo pokemon %s?\n", ponteiro_pokedex->nome);
	for(i=0;i<3;i++){		
		acao *ponteiro_acao = obter_acao(ponteiro_pokedex->acao_id[i]);
		if (ponteiro_acao == NULL) { //checagem de ação não encontrada
			printf("%d. [ERRO: Ação ID %d indisponível]\n", i+1, ponteiro_pokedex->acao_id[i]);
			continue; //pula para o proximo i
		}
		if (ponteiro_pokemon->sp_atual >= ponteiro_acao->custo_sp){
		    printf("%d - %s (Custo: %d SP)\n", i+1, ponteiro_acao->nome, ponteiro_acao->custo_sp);
		} else {
		    printf("%d - %s (SP insuficiente)\n", i+1, ponteiro_acao->nome);
		}
	}
	printf("4. Descansar (Recupera 50 de SP)\n");
	do{
		printf("Treinador, escolha a ação do %s nessa rodada:\n", ponteiro_pokedex->nome);
		scanf("%d",&op);
		limpar_buffer();
		if (op<1 || op>4) {
		    printf("ERRO: Ação inválida!\n");
		    continue;
		}
		 // Se NÃO for descanso, valida SP
        if (op >= 1 && op <= 3) {
            int id_acao = ponteiro_pokedex->acao_id[op-1];
            acao *escolha = obter_acao(id_acao);
            if (!escolha) {
                printf("Ação inválida.\n");
                continue;
            }
            if (escolha->custo_sp > ponteiro_pokemon->sp_atual) {
                printf("SP insuficiente.\n");
                continue;
            }
        }
        break;
	}while(1);
	return op-1; // 0 a 2 = ações  3 = descansar
}

int calcular_dano(pokemon *atacante, pokemon *defensor, acao *acao_usada) {
    // Obtenha as stats base da Pokedex, pois o Pokemon ativo só tem HP/SP atual
    pokedex *def_template = obter_pokedex(defensor->id_pokedex);
    pokedex *atk_template = obter_pokedex(atacante->id_pokedex);
    if (!atk_template || !def_template) {
	    printf("ERRO CRITICO: Template inexistente.\n");
	    return 1;
	}
    // FÓRMULA BÁSICA DE DANO
    // Dano = (Poder da Ação + ATK Base do Atacante) - (DEF Base do Defensor)
    int dano_bruto = acao_usada->poder + atk_template->atk_base;
    int dano_final = dano_bruto - def_template->def_base;
    // Garanta que o dano não seja negativo (mínimo 1 de dano)
    if (dano_final > 0) {
        return dano_final;
    } else {
        return 1; // Dano mínimo
    } 
}

void verificar_nocaute(batalha *batalha_atual, pokemon *pkm_instancia, int num_equipe) {
    
    if (pkm_instancia == NULL || pkm_instancia->vivo == 0) {
        return; // Já nocauteado ou inválido
    }

    // 1. Verificação de Nocaute por HP ou SP
    if (pkm_instancia->hp_atual <= 0 || pkm_instancia->sp_atual <= 0) {
        
        pkm_instancia->vivo = 0; // Marca a instância como nocauteada
        
        // 2. Atualiza o contador de derrotados na Batalha
        if (num_equipe == 1) {
            batalha_atual->pokemons_derrotados_eq1++;
            printf("\nPOKEMON DA EQUIPE 1 FOI NOCAUTEADO!\n");
        } else {
            batalha_atual->pokemons_derrotados_eq2++; // CORRIGIDO: batalada_atual -> batalha_atual
            printf("\nPOKEMON DA EQUIPE 2 FOI NOCAUTEADO!\n");
        }

        // 3. Verifica se a equipe tem substitutos
        int derrotados = (num_equipe == 1) ? batalha_atual->pokemons_derrotados_eq1 : batalha_atual->pokemons_derrotados_eq2;
        
        if (derrotados < 3) {
            // A equipe tem substitutos, pede nova escolha
            int id_equipe = (num_equipe == 1) ? batalha_atual->equipe1_id : batalha_atual->equipe2_id;
            
            limpar_tela();
            printf("Treinador da Equipe %d, seu Pokémon desmaiou. Escolha um substituto.\n", num_equipe);

            // Pergunta um novo Pokémon (apenas vivos serão aceitos pelo perguntar_pokemon)
            int novo_ativo_id = perguntar_pokemon(id_equipe); 

            // 4. Atualiza o Pokémon Ativo na struct Batalha
            if (num_equipe == 1) {
                batalha_atual->pokemon_ativo_eq1 = novo_ativo_id;
            } else {
                batalha_atual->pokemon_ativo_eq2 = novo_ativo_id;
            }
            limpar_tela();
        } else {
            // Fim de jogo, a equipe perdeu
            // O status será setado no loop principal (executar_batalha)
            printf("Fim de batalha. A equipe %d perdeu!\n",num_equipe);
        }
    }
}


void executar_batalha(batalha *batalha_atual){
	equipe *ponteiro_equipe1 = obter_equipe(batalha_atual->equipe1_id);
	equipe *ponteiro_equipe2 = obter_equipe(batalha_atual->equipe2_id);
	printf("Iniciando Batalha! %s vs %s\n",
	(ponteiro_equipe1 != NULL ? ponteiro_equipe1->nome : "Equipe 1"), 
    (ponteiro_equipe2 != NULL ? ponteiro_equipe2->nome : "Equipe 2"));
	// 2. O Loop Principal
	while (batalha_atual->pokemons_derrotados_eq1 < 3 && 
           batalha_atual->pokemons_derrotados_eq2 < 3) {
		
        executar_turno_completo(batalha_atual);
	}
    // 3. Finaliza a Batalha
    encerrar_batalha(batalha_atual);
}

void executar_turno_completo(batalha *batalha_atual) {
	
	int dano1 = 0;
	int dano2 = 0;
	// 1. Incrementa o contador de turnos
    batalha_atual->turnos_total++;
    int turno_num = batalha_atual->turnos_total;
    limpar_tela();
    printf("====================== TURNO %d ======================\n", turno_num);
    // 2. Obter ponteiros de instância e moldes para facilitar o acesso
	pokemon *pkm1 = obter_pokemon(batalha_atual->pokemon_ativo_eq1);
	pokemon *pkm2 = obter_pokemon(batalha_atual->pokemon_ativo_eq2);
	if (!pkm1 || !pkm2) {
	    printf("ERRO CRÍTICO: Pokémon ativo inválido.\n");
	    return;
	}
	pokedex *tpl1 = obter_pokedex(pkm1->id_pokedex);
	pokedex *tpl2 = obter_pokedex(pkm2->id_pokedex);
	if (!tpl1 || !tpl2) {
	    printf("ERRO CRÍTICO: Template de Pokémon ausente.\n");
	    return;
	}
    //Antes de prosseguir, imprimir recursos dos pokemons para auxiliar o usuário em suas escolhas.
    printf("\n--- STATUS ATUAL ---\n");
	printf("%s - HP: %d | SP: %d\n", tpl1->nome, pkm1->hp_atual, pkm1->sp_atual);
	printf("%s - HP: %d | SP: %d\n", tpl2->nome, pkm2->hp_atual, pkm2->sp_atual);
	printf("--------------------\n\n");
	// 3. Escolha de Ações
    int acao1_id = perguntar_acao(pkm1->id_pokemon);
    int acao2_id = perguntar_acao(pkm2->id_pokemon);
    // 4. Definir a Ordem
    int ordem = definir_ordem(pkm1->id_pokemon, pkm2->id_pokemon);
    // 5. Aplicar o Turno
    // 5a. ATAQUE DO MAIS RÁPIDO / PRIMEIRA AÇÃO
     if (ordem == 1) { // Pkm 1 ataca primeiro
        aplicar_acao(batalha_atual, pkm1, pkm2, acao1_id, 1, &dano1);
    } else { // Pkm 2 ataca primeiro
        aplicar_acao(batalha_atual, pkm2, pkm1, acao2_id, 2, &dano2);
    }
    // Verifica se o alvo (o mais lento) sobreviveu para o contra-ataque
    pokemon *pkm_lento = (ordem == 1) ? pkm2 : pkm1;
    
	if (pkm_lento->vivo == 1) {
	    // Contra-ataque normal
	    if (ordem == 1) {
	        aplicar_acao(batalha_atual, pkm2, pkm1, acao2_id, 2, &dano2);
	    } else {
	        aplicar_acao(batalha_atual, pkm1, pkm2, acao1_id, 1, &dano1);
	    }
	} 
 	// 6. Registro de Turno (Passo 8)
    registrar_turno(batalha_atual->id_batalha, turno_num, 
    pkm1->id_pokemon, pkm2->id_pokemon, 
    acao1_id, acao2_id, 
    dano1, dano2, ordem, 
    pkm1->hp_atual, pkm2->hp_atual);
}

void encerrar_batalha(batalha *batalha_atual) {
	if (!batalha_atual) {
        printf("ERRO: Batalha inválida.\n");
        return;
    }
	limpar_tela();
    if (batalha_atual->pokemons_derrotados_eq1 == 3) {
        // Equipe 1 perdeu
        batalha_atual->vencedor_id = batalha_atual->equipe2_id;
        printf("\nFIM DE JOGO! Equipe Vencedora: %s\n", obter_equipe(batalha_atual->equipe2_id)->nome);
    } else if (batalha_atual->pokemons_derrotados_eq2 == 3) {
        // Equipe 2 perdeu
        batalha_atual->vencedor_id = batalha_atual->equipe1_id;
        printf("\nFIM DE JOGO! Equipe Vencedora: %s\n", obter_equipe(batalha_atual->equipe1_id)->nome);
    } else {
        // Caso de erro ou finalização forçada.
        batalha_atual->vencedor_id = 0;
        printf("\nBATALHA ENCERRADA SEM VENCEDOR CLARO.\n");
    }

    for (int e = 0; e < 2; e++) { //loop para ajudar pokemons da equipe 1 e depois equipe 2
        equipe *eq;

		if (e == 0) {
		    eq = obter_equipe(batalha_atual->equipe1_id);
		} else {
		    eq = obter_equipe(batalha_atual->equipe2_id);
		}
		if(!eq){
			continue; //pula para o proximo
		}

        for (int i = 0; i < 3; i++) {
            pokemon *p = obter_pokemon(eq->pokemon_id[i]);
            if (p == NULL) continue;
            pokedex *tpl = obter_pokedex(p->id_pokedex);
			if (tpl) { //se encontrado o template, reseta os valores:
				p->hp_atual = tpl->hp_base;
	            p->sp_atual = tpl->sp_base;
	            p->vivo = 1; // 1 = VIVO
	    	}
        }
    }
    batalha_atual->status = 1; // Marca como finalizada
    criar_resultado(batalha_atual);
    pausar();
}



//FUNÇÕES AUXILIARES

batalha* obter_batalha(int id_batalha) {
    for (int i = 0; i < batalha_tam; i++) {
        if (batalha_catalogo[i].id_batalha == id_batalha) {
            return &batalha_catalogo[i];
        }
    }
    return NULL;
}

void listar_batalhas(){
    printf("\n============ HISTÓRICO COMPACTO DE BATALHAS ============\n");
    printf("%-5s | %-20s | %-10s\n", "ID", "Batalha", "Vencedor");
    printf("------|----------------------|------------\n");

    for (int i = 0; i < batalha_tam; i++) {
        batalha *b = &batalha_catalogo[i];
        
        // Obter nomes das equipes para display (usando placeholder seguro)
        equipe *eq1 = obter_equipe(b->equipe1_id);
        equipe *eq2 = obter_equipe(b->equipe2_id);
        
        const char *nome1 = (eq1 != NULL) ? eq1->nome : "Equipe N/A (1)";
        const char *nome2 = (eq2 != NULL) ? eq2->nome : "Equipe N/A (2)";
        
        char battle_desc[40];
        // Limita o tamanho da string para caber na coluna de 20 caracteres
        snprintf(battle_desc, 39, "%.9s vs %.9s", nome1, nome2); 

        const char *vencedor_str;
        if (b->status == 1 && b->vencedor_id != 0) {
            // Batalha finalizada, mostra o vencedor
            equipe *vencedor = obter_equipe(b->vencedor_id);
            vencedor_str = (vencedor != NULL) ? vencedor->nome : "ID Válido";
        } else if (b->status == 1 && b->vencedor_id == 0) {
             vencedor_str = "EMPATE";
        } else {
            vencedor_str = "EM CURSO";
        }

        printf("%-5d | %-20s | %-10s\n", 
               b->id_batalha, 
               battle_desc, 
               vencedor_str);
    }
    printf("========================================================\n");
}

// Função auxiliar para aplicar dano/SP
void aplicar_acao(batalha *batalha_atual, pokemon *atacante, pokemon *defensor, int acao_id, int num_equipe_atacante, int *dano_registro) {
    
    if (acao_id == 3) { // Ação de Descansar (índice 3 do menu)
        // 1. Aplica SP
        atacante->sp_atual += RECUPEARACAO_SP_DESCANSO; 
        pokedex *template_pkm = obter_pokedex(atacante->id_pokedex);
        if (atacante->sp_atual > template_pkm->sp_base) {
            atacante->sp_atual = template_pkm->sp_base; // Limita ao máximo
        }
        printf("%s DESCANSOU e recuperou %d SP! (SP atual: %d)\n", 
               template_pkm->nome, RECUPEARACAO_SP_DESCANSO, atacante->sp_atual);
        *dano_registro = 0;
        
    } else { // Ação de Ataque (Índice 0, 1 ou 2)
        // 1. Encontra a ação template
        pokedex *atk_template = obter_pokedex(atacante->id_pokedex);
        acao *acao_usada = obter_acao(atk_template->acao_id[acao_id]); // acao_id é o índice do array!

        if (acao_usada == NULL) {
            printf("ERRO: Ação não encontrada para %s.\n", atk_template->nome);
            *dano_registro = 0;
            return;
        }
        
		// Verifica se o atacante tem SP suficiente
        if (atacante->sp_atual < acao_usada->custo_sp) {
            printf("%s tentou usar %s, mas não tinha SP suficiente! Ação falhou.\n", atk_template->nome, acao_usada->nome);
            *dano_registro = 0;
            return; 
        }

        // 2. Calcula e aplica Dano / Subtrai SP
        int dano_calc = calcular_dano(atacante, defensor, acao_usada);
        

        defensor->hp_atual -= dano_calc;
        atacante->sp_atual -= acao_usada->custo_sp;

        *dano_registro = dano_calc; // Registra o dano causado
        
        pokedex *def_template = obter_pokedex(defensor->id_pokedex);

        printf("%s usou %s, causou %d de dano em %s! (HP de %s: %d) \n", 
               atk_template->nome, acao_usada->nome, dano_calc, 
               def_template->nome, def_template->nome, defensor->hp_atual);

        // 3. Verifica Nocaute imediatamente
        verificar_nocaute(batalha_atual, defensor, (num_equipe_atacante == 1) ? 2 : 1);
    }
}

void set_proximo_id_batalha(int novo_id) {
    proximo_id_batalha = novo_id;
}
