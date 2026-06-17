# Pokémon Battle

Sistema em C inspirado no universo de Pokémon, com foco em **gerenciamento de dados, CRUD, persistência em arquivos e batalhas 1v1 por turnos**.

## Visão geral

Este projeto foi desenvolvido como um exercício prático de programação em C, com foco na implementação de CRUDs completos e na construção de uma arquitetura modular com módulos que se relacionam entre si para sustentar as regras de negócio do jogo.

A interação ocorre por meio de menus em terminal, permitindo gerenciar entidades, registrar batalhas, gerar estatísticas e persistir dados em arquivos.

## O que este projeto treinou

- Construção de **CRUDs completos** em C.
- Organização do código em **múltiplos módulos** (`.c` / `.h`).
- Uso de **estruturas**, **ponteiros** e **vetores**.
- **Persistência em arquivos texto**.
- Validação de entrada e navegação por **menus no terminal**.
- Modelagem de relações entre entidades.
- Regras de negócio para batalha, histórico e ranking.

## Cobertura de operações CRUD por módulo

> **Legenda:** ✅ implementado | — não implementado | ⚠️ parcial / automatizado

| Módulo | Create | Read | Update | Delete | Observação |
|---|---:|---:|---:|---:|---|
| Ação | ✅ | ✅ | ✅ | ✅ | CRUD completo |
| Pokédex | ✅ | ✅ | ✅ | ✅ | CRUD completo |
| Equipe | ✅ | ✅ | ✅ | ✅ | CRUD completo |
| Treinador | ✅ | ✅ | ✅ | ✅ | CRUD completo |
| Pokémon (instâncias) | ✅ | ✅ | — | ✅ | CRUD parcial; instâncias são clonadas da Pokédex |
| Batalha | ✅ | ✅ | — | — | Criação e consulta do histórico de batalhas |
| Turno | ✅ | ✅ | — | — | Log de cada turno da batalha |
| Resultado | ✅ | ✅ | — | — | Registro automático ao fim da batalha |
| Ranking | — | ✅ | ✅ | ✅ | Atualização do leaderboard e limpeza/reset |
| Estatística | — | ✅ | ✅ | ✅ | Resumo global e limpeza/reset |

## Funcionalidades

- Gerenciamento de **Pokédex**.
- Gerenciamento de **Ações**.
- Gerenciamento de **Equipes**.
- Gerenciamento de **Treinadores**.
- Criação de **Pokémon instância** a partir de um molde da Pokédex.
- Batalhas **1v1** por turnos.
- Histórico de batalhas e turnos.
- Ranking de equipes.
- Estatísticas globais da partida.
- Salvamento e carregamento automático dos dados.

## Arquitetura do projeto

![Diagrama de módulos](docs/diagrama-modulos.png)

O projeto é dividido em módulos para separar responsabilidades:

- `menu.c` / `menu.h`: interface em terminal e navegação entre opções.
- `persistencia.c` / `persistencia.h`: carregamento e salvamento dos dados.
- `acao.c`, `pokedex.c`, `equipe.c`, `treinador.c`, `pokemon.c`: entidades principais e seus CRUDs.
- `batalha.c`, `turno.c`, `resultado.c`: fluxo de combate e histórico.
- `ranking.c`, `estatistica.c`: agregação de resultados e indicadores globais.
- `utils.c` / `utils.h`: funções auxiliares.

## Relacionamento entre módulos

Os módulos do sistema não funcionam de forma isolada. Eles representam entidades que se relacionam para sustentar as regras de negócio do jogo.

- A Pokédex define as espécies disponíveis.
- Pokémon são instâncias criadas a partir da Pokédex.
- Equipes agrupam Pokémon.
- Treinadores controlam equipes.
- Batalhas ocorrem entre equipes.
- Resultados alimentam rankings e estatísticas.

Essa estrutura foi projetada para exercitar modelagem de domínio e integração entre módulos independentes.

## Persistência

Os dados são armazenados em arquivos texto dentro de `src/dados/`, o que permite carregar o estado do jogo ao iniciar e salvar as alterações ao sair.

Arquivos de dados principais:

- `acao.txt`
- `pokedex.txt`
- `pokemon.txt`
- `equipe.txt`
- `treinador.txt`
- `batalha.txt`
- `turno.txt`
- `resultado.txt`
- `ranking.txt`
- `estatistica.txt`

## Como executar

O projeto foi organizado para compilar no Windows com **Dev-C++ / MinGW** e C99.

### Opção 1: Dev-C++

Abra o arquivo de projeto em `src/Pokemon_Battle.dev` e compile normalmente.

### Opção 2: GCC / MinGW

Use o `Makefile.win` disponível em `src/` e compile o projeto a partir dessa pasta.

> Observação: o programa usa caminhos relativos para os arquivos de dados, então é importante executá-lo com o diretório de trabalho apontando para `src/`.

## Estrutura resumida

```text
src/
├── acao.c / acao.h
├── batalha.c / batalha.h
├── equipe.c / equipe.h
├── estatistica.c / estatistica.h
├── menu.c / menu.h
├── persistencia.c / persistencia.h
├── pokedex.c / pokedex.h
├── pokemon.c / pokemon.h
├── ranking.c / ranking.h
├── resultado.c / resultado.h
├── treinador.c / treinador.h
├── turno.c / turno.h
├── utils.c / utils.h
└── dados/
    ├── acao.txt
    ├── batalha.txt
    ├── equipe.txt
    ├── estatistica.txt
    ├── pokedex.txt
    ├── pokemon.txt
    ├── ranking.txt
    ├── resultado.txt
    ├── treinador.txt
    └── turno.txt
```

## Sobre a versão do projeto

Este repositório representa uma versão finalizada do sistema, com menus funcionais, persistência em arquivos e múltiplos módulos de gerenciamento de dados.

## Licença

Projeto acadêmico / pessoal. Uso livre para estudo e portfólio.

