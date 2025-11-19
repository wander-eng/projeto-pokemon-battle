Pokedex pokedex_teste[6] = {
    {1, "Pikachu", 100, 100, 10, 10, 10, {1,2,4}},
    {2, "Charizard", 200, 200, 20, 10, 15, {1,2,3},
    {3, "Bulbasaur", 120, 80, 8, 14, 8, {1,2,4}},
    {4, "Squirtle", 90, 110, 14, 8, 8, {1,2,4}},
    {5, "Pidgey", 90, 110, 14, 8, 8, {1,2,4}},
    {6, "Rattata", 90, 110, 14, 8, 8, {1,2,4}}
};

Pokemon pokemon_teste[6] = {
    {1, 1, 100, 100, 1},
    {2, 2, 200, 200, 1},
    {3, 2, 200, 200, 1},
    {4, 3, 120, 100, 1},
    {5, 5, 90, 110, 1},
    {6, 4, 90, 110, 1}
};

Acao acao_teste[4] = {
    {1, "Investida", 20, 20, 100},
    {2, "Pancada", 30, 40, 200},
    {3, "Megasoco", 50, 70, 500},
    {4, "Mordida", 40, 55, 300},
};


Treinador treinador_teste[2] = {
	{1,"Zeca", 500,{1,0,0}},
	{2,"Pagodinho", 500,{2,0,0}}
}


Equipe equipes_teste[2] = {
    {1, "A Team", {1, 2, 3}, 1},
    {2, "B Squad", {4, 5, 6}, 2}
};

/*A partir daqui entra os structs batalha, turno e resultado. 
Esses criam resultados durante a execução do código e, portanto, devo ir atrás de
criar a função de simulação de batalha para ter essa representação genérica para testes desse ponto em diante.*/
