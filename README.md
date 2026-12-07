# Seven Shards: Ashes of Aldoria

Platformer 2D de fantasia sombria para PSP (C++17, SDL2, pspdev). Design completo em
[`docs/SEVEN_SHARDS_DESIGN.md`](docs/SEVEN_SHARDS_DESIGN.md).

## Estado

Fase de **M0/M1 + fase 1-1** (Vilarejo em Cinzas), com placeholders de arte (formas coloridas).
Já tem: movimento e pulo conforme o design (pulo variável, coyote time, buffer), plataformas
finas (Baixo + X desce), blocos de moeda, espinhos, ataque básico, pisão, 2 criaturas
(Rato da Peste e Espantalho Vivo), XP e nível, fogueira como checkpoint, morte, itens
(moeda, carne seca, Coração Negro) e bandeira de fim de fase.

Ainda **não** tem: texto na tela (a fonte com acentos é do M1; por enquanto só há números e
barras), áudio, mapa do mundo, menus, save, loja, classes.

## Controles

| PSP | PC (teste) |
|---|---|
| D-pad / analógico | Setas |
| X (pular) | Z ou Espaço |
| Quadrado (atacar) | X |
| X / Start (confirmar na tela de morte) | Enter ou Z |
| | Esc: sair |

## Compilar para PSP (GitHub Actions)

1. Suba o repositório no GitHub.
2. O workflow `.github/workflows/build.yml` compila com `ghcr.io/pspdev/pspdev:latest`.
3. Baixe o artefato **SevenShards-PSP** e copie a pasta `PSP/GAME/SevenShards` para o cartão.
4. No PPSSPP Gold (Android): aba Jogos, abra a pasta e toque em `EBOOT.PBP`.

> O código ainda **não foi compilado com o pspdev**. O primeiro run do Actions é o teste do M0.
> Pontos a conferir se falhar: `find_package(SDL2)`/nomes dos alvos no CMake, índices de botões
> em `src/main.cpp` (namespace `btn`) e caminho dos assets (`diretorioBase`).

## Testar a lógica no PC (sem SDL)

```
g++ -std=c++17 -fno-exceptions -fno-rtti src/mapa.cpp src/jogador.cpp src/criatura.cpp \
    src/jogo.cpp tests/teste_logica.cpp -o teste_logica && ./teste_logica
```

Rodar da raiz do repositório. Com SDL2 instalado: `cmake -S . -B build && cmake --build build`
e `./build/SevenShards`.

## Editar a fase

`assets/fases/1-1.map` é texto puro (legenda no design, seção 11.6). Para regerar o mapa
a partir do script: `python3 tools/gerar_mapa_1_1.py`. Valores das criaturas:
`assets/dados/criaturas.csv`.

## Decisões em aberto

- Valor das moedas (inimigos e blocos): hoje cada moeda vale 1 e inimigos não dropam.
- Dano de espinho: valor inicial 12 (`DANO_ESPINHO` em `src/jogo.hpp`).
- Linha do tempo da história (Pedra quebrada há 17+ anos x invasão atual).
