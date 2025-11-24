#include <stdio.h>
#include <stdlib.h>
#include "utils.h"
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

int main() {
    carregar_tudo();
    menu_principal();
    salvar_tudo();
    return 0;
}
