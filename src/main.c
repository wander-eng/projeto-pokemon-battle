#include <stdio.h>
#include <stdlib.h>

#include "menu.h"
#include "persistencia.h"
#include "pokedex.h"
#include "pokemon.h"
#include "acao.h"
#include "equipe.h"
#include "treinador.h"
#include "batalha.h"
#include "turno.h"
#include "resultado.h"
#include "estatistica.h"
#include "ranking.h"
#include "utils.h"
int main() {
	limpar_buffer();
    carregar_tudo();
    menu_principal();
    salvar_tudo();
    return 0;
}
