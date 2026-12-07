# SEVEN SHARDS: Ashes of Aldoria

> Platformer 2D de ação e fantasia sombria para PSP, no estilo Super Mario, só que adulto: sangue, demônios, perda e escolhas ruins.
> **Todo o jogo em português do Brasil. Só o título é em inglês.**
> Linguagem: C++ (PSPSDK / pspdev). Build: GitHub Actions. Teste: PPSSPP Gold (Android).

**Estado:** fase de design (versão 2.1). Nenhum código escrito.
**Classificação alvo:** 18+ (violência gráfica, sangue, desmembramento, morte, palavrões, luto e sacrifício).
**Nota:** todos os números são valores iniciais e serão ajustados nos testes.

---

## 1. Visão geral

| Item | Definição |
|---|---|
| Título | Seven Shards: Ashes of Aldoria |
| Gênero | Platformer 2D com combate, classes e progressão (RPG leve) |
| Plataforma | PSP (EBOOT.PBP), testado no PPSSPP Gold |
| Resolução | 480x272, 60 FPS |
| Mundos | 7 (28 fases: 3 normais + 1 chefe por mundo) |
| Classes | 6, escolhidas no Mundo 2 |
| Criaturas | Conjunto único por mundo, com demônios em ascensão a partir do Mundo 4 |
| Chefe final | Vhal'Zorath, o Devorador de Reinos (demônio) |
| Finais | 3 (Selo, Destruição, Pacto) |
| Duração estimada | 2 a 3 horas na primeira vez |
| Idioma | Português do Brasil (UTF-8, fonte com acentos) |

### Pilares
1. **Controle preciso:** pulo variável, coyote time, buffer de comando.
2. **Brutalidade com consequência:** combate sujo, execuções, morte frequente.
3. **Cada classe joga diferente:** ataques, movimento e rotas secretas próprias.
4. **Cada mundo tem identidade:** mecânica, criaturas e chefe só dele.
5. **Escopo realista:** tudo definido por dados (arquivos), pouco código especial.

---

## 2. Tom e linguagem

### Estilo de escrita
- Direto, seco, sem enfeite. Frases curtas. Nada de "heroísmo bonitinho".
- Narrador e sistema falam com o jogador na segunda pessoa: "Você morreu.", "Mate-os.", "Não pare."
- Palavrão permitido nas falas de personagens (Brom, Sombra, Malachar), com moderação. O sistema não xinga.
- Sem eufemismo: ninguém "desaparece", **morre**. Ninguém "é derrotado", **é abatido**.

### Textos do sistema (exemplos)
| Situação | Texto |
|---|---|
| Morte | **VOCÊ MORREU** |
| Fase concluída | **FASE CONCLUÍDA** |
| Chefe derrotado | **INIMIGO ABATIDO** |
| Subir de nível | **VOCÊ FICOU MAIS FORTE** |
| Salvar na fogueira | "A fogueira queima. Você respira." |
| Menu | NOVO JOGO / CONTINUAR / OPÇÕES / CRÉDITOS |
| Tela de morte | TENTAR DE NOVO / VOLTAR AO MAPA |

### Frases da tela de morte (sorteadas)
- "Fraco."
- "Eles não vão parar. Você vai?"
- "Levante. Ou fique aí apodrecendo."
- "Mais um corpo para os corvos."
- "Aldoria não espera por quem morre."
- "Dói? Devia."
- "Você morreu. De novo."
- "O Devorador agradece."

### Violência e conteúdo
- Sangue, respingos e partes de corpos em pixel art. Opção **Sangue: Ligado/Desligado** (padrão: ligado).
- **Execuções** animadas (ver seção 8).
- Cadáveres permanecem no cenário. Cenários com enforcados, sacrifícios, aldeias queimadas.
- Sem conteúdo sexual explícito.

---

## 3. História

### Prólogo
Há mil anos, os reis de Aldoria prenderam **Vhal'Zorath, o Devorador de Reinos**, um demônio que comeu nove cidades antes de ser selado dentro de uma gema: a **Pedra-Sol**. Ela ficou no trono de Aldoria e manteve o demônio dormindo por mil anos.

Na **Noite da Lua Vazia**, o Arquimago **Malachar** quebrou a Pedra-Sol em **sete Estilhaços**. A filha dele, Lira, tinha morrido de peste. O demônio prometeu devolvê-la. Era mentira.

Os Estilhaços voaram para os sete cantos do reino. Cada um entrou no corpo de algo poderoso e o corrompeu. Vhal'Zorath ainda está preso, mas já sussurra, e as criaturas dele atravessam as rachaduras do selo.

### Início
**Kai** tem 17 anos. Órfão, criado por **Orin**, o Guardião do Trono. Na primeira noite do jogo, demônios invadem o vilarejo. Eles queimam tudo. Orin é empalado diante de Kai.

Antes de morrer, Orin entrega a Kai uma espada velha e uma lanterna com uma voz dentro: **Pip**.

> *"Reúna os Estilhaços. Reforje o selo. Não confie em nenhum... Corra, garoto. Não olhe para trás."*

### Personagens
| Personagem | Papel | Notas |
|---|---|---|
| **Kai** | Protagonista (nome editável) | Teimoso, calado, cheio de raiva. Tem um Estilhaço dentro do peito e não sabe. |
| **Pip** | Lanterna viva, guia, dicas | Sarcástica, boca suja, medo de escuro. Não lembra a própria origem. |
| **Orin** | Mentor, morre no prólogo | Mentiu para Kai durante a vida inteira. |
| **Brom** | Ferreiro anão, lojista | Veterano cínico, sem paciência. "Compra ou morre." |
| **Malachar** | Arquimago Caído (chefe do Mundo 6) | Pai que perdeu a filha e vendeu o mundo por ela. |
| **Lira** | Filha de Malachar | Ver reviravolta. |
| **Vhal'Zorath** | Demônio, chefe final | Calmo, paciente, fala como se já tivesse vencido. |
| **Os Seis Mortos** | Mestres das classes | Ver abaixo. |

### Os Seis Mortos (Mundo 2)
Heróis antigos, mortos pelo demônio, presos como fantasmas no bosque. Cada um ensina uma classe em troca de uma promessa: **vingança**.

| Espírito | Classe | Como morreu |
|---|---|---|
| **Valen** | Espadachim | Traído por um irmão de armas, esfaqueado pelas costas |
| **Mirelle** | Mago | Queimada viva como bruxa pelo povo que ela protegia |
| **Tarek** | Caçador | Enforcado numa árvore do bosque |
| **Brunhild** | Guardião | Morreu segurando uma ponte contra uma legião |
| **Sombra** | Assassino | Envenenado por quem o contratou |
| **Vesper** | Necromante | Coveira que levantava os mortos para proteger a aldeia. Enterrada viva pelos mesmos aldeões |

Na **Provação dos Mortos**, Kai testa cada classe numa arena curta antes de escolher. Os cinco que ele **não** escolher reaparecem no último combate e emprestam força a ele.

### Arco por mundo
| Mundo | Evento |
|---|---|
| 1. Campos de Aldoria | Kai atravessa o reino queimado. Mata Gorrak e arranca o **Estilhaço da Terra** da carcaça. |
| 2. Floresta dos Sussurros | Provação dos Mortos, escolha da classe. Mata a Velha Raiz e pega o **Estilhaço da Vida**. |
| 3. Minas do Silêncio | Pip admite que Orin conhecia Malachar. Mata Vitreia e pega o **Estilhaço da Luz**. |
| 4. Deserto de Cinzas | Primeiros demônios. Kai lê nas ruínas a verdade sobre a Pedra-Sol. Mata Sethrak e pega o **Estilhaço do Fogo**. |
| 5. Picos do Lamento | Tempestade separa Kai e Pip. Kai segue sozinho, no frio, rodeado de mortos. Mata Glacivor e pega o **Estilhaço da Geada**. |
| 6. Forja do Abismo | Malachar usa almas como combustível para ressuscitar Lira. Ele morre no próprio ataque final e Kai pega o **Estilhaço da Tempestade**. |
| 7. Abismo | Kai entra no inferno que se abriu sob o trono. Enfrenta Vhal'Zorath. |

### Reviravoltas
1. **Pip é Lira.** Orin roubou a alma da filha de Malachar e a prendeu na lanterna para impedir o ritual. Malachar reconhece a lanterna no Mundo 6. Pip só descobre ali.
2. **O sétimo Estilhaço está em Kai.** Orin não o encontrou: ele o **colocou** no peito do bebê para escondê-lo. O selo só se refaz com o sétimo Estilhaço, e o sétimo está num corpo vivo.
3. **Vhal'Zorath precisa de Kai.** Sem o Estilhaço da Alma, o demônio não consegue sair. Ele não luta para vencer. Luta para ver Kai ceder.

### Decisão final
Antes do combate final, Vhal'Zorath oferece a Kai poder total, a volta de Orin e a vida de Lira/Pip. Se Kai **aceitar**, o jogo acaba no **Final do Pacto**. Se **recusar**, a luta começa.

### Finais
| Final | Condição | Resultado |
|---|---|---|
| **Selo** | Recusar o pacto e vencer com menos de 7 Luas de Sangue | Kai usa o Estilhaço da Alma para refazer o selo. Ele morre. Aldoria vive em cinzas. Pip fica sozinha. |
| **Destruição** | Recusar o pacto e vencer com as **7 Luas de Sangue** | Kai destrói o demônio de vez. Sobrevive, mas com o corpo marcado. Pip é libertada e parte. Kai fica sozinho num reino morto. |
| **Pacto** | Aceitar a oferta | Kai vira o novo Devorador. Aldoria queima. Créditos em vermelho. |

---

## 4. Mundos, criaturas e chefes

Cada mundo tem: 3 fases + 1 chefe, uma **Lua de Sangue** escondida (na fase 3), 2 **Corações Negros** escondidos, uma **fogueira** a meio de cada fase, 4 a 5 criaturas comuns exclusivas, 1 criatura de elite ou mini-chefe e um chefe.

Dimensão máxima de fase: 256 x 17 tiles. Duração média: 3 a 4 minutos.

### Mundo 1: Campos de Aldoria
- **Tema:** vilarejos queimados, estradas com enforcados, pontes quebradas, corvos.
- **Mecânica:** fundamentos, blocos de moedas, ataque básico. Herói: Kai com espada simples.
- **Fases:** 1-1 Vilarejo em Cinzas, 1-2 Estrada dos Enforcados, 1-3 Ponte Quebrada, 1-4 Covil do Javali (chefe).
- **Nível esperado ao final:** 5.

| Criatura | HP | ATK | DEF | XP | Comportamento |
|---|---|---|---|---|---|
| Rato da Peste | 20 | 12 | 2 | 5 | Corre e morde, causa veneno leve |
| Corvo Carniceiro | 15 | 14 | 0 | 6 | Voa em onda e mergulha |
| Espantalho Vivo | 30 | 15 | 4 | 8 | Parado até você chegar perto, ataca com foice |
| Cultista Esfarrapado | 28 | 16 | 3 | 9 | Arremessa tochas à distância |
| **Elite: Carrasco de Aldoria** | 180 | 24 | 10 | 40 | Machado grande, golpes lentos e brutais |

### Mundo 2: Floresta dos Sussurros
- **Tema:** bosque apodrecido, árvores com rostos, sacrifícios, névoa.
- **Mecânica:** cipós, plataformas que caem, caminhos escondidos.
- **Fases:** 2-1 Portão do Bosque (escolha da classe), 2-2 Clareira dos Sacrifícios, 2-3 Copas Podres, 2-4 Coração da Raiz (chefe).
- **Nível esperado:** 8.

| Criatura | HP | ATK | DEF | XP | Comportamento |
|---|---|---|---|---|---|
| Roseira Carniceira | 45 | 22 | 6 | 12 | Planta fixa, cospe espinhos |
| Vespa-Carniça | 30 | 20 | 2 | 10 | Voa e persegue |
| Lobo Maldito | 60 | 26 | 8 | 15 | Investe em linha reta |
| Enforcado | 35 | 24 | 3 | 12 | Pendurado nas árvores, cai quando você passa |
| **Elite: Lobisomem da Lua Vazia** | 220 | 34 | 12 | 60 | Rápido, salta e agarra |

### Mundo 3: Minas do Silêncio
- **Tema:** minas abandonadas, cristais que parecem sangue, silêncio total.
- **Mecânica:** zonas escuras com tochas, cristais que refletem, vagonete (3-2).
- **Fases:** 3-1 Túneis Cegos, 3-2 Corrida de Vagonete, 3-3 Lago dos Ecos, 3-4 Trono de Vidro (chefe).
- **Nível esperado:** 11.

| Criatura | HP | ATK | DEF | XP | Comportamento |
|---|---|---|---|---|---|
| Morcego de Cripta | 40 | 28 | 2 | 14 | Pendurado no teto, ataca em mergulho |
| Aranha Tecelã | 70 | 32 | 8 | 20 | Desce por fio, teia que prende |
| Mineiro Possuído | 90 | 36 | 10 | 24 | Picareta e dinamite |
| Golem de Cristal | 120 | 35 | 20 | 30 | Lento, reflete magia fraca |
| **Elite: Rastejador de Gemas** | 350 | 45 | 18 | 80 | Verme gigante que atravessa o chão |

### Mundo 4: Deserto de Cinzas
- **Tema:** dunas, ossadas, tumbas, templos profanados.
- **Mecânica:** areia movediça, tempestade de areia (visão reduzida), armadilhas de fogo.
- **Primeiros demônios aparecem aqui.**
- **Fases:** 4-1 Estrada de Ossos, 4-2 Oásis Maldito, 4-3 Tumba Afundada, 4-4 Santuário do Faraó (chefe).
- **Nível esperado:** 14.

| Criatura | HP | ATK | DEF | XP | Comportamento |
|---|---|---|---|---|---|
| Escorpião Gigante | 110 | 42 | 14 | 26 | Ferrão rápido |
| Espectro de Areia | 90 | 46 | 6 | 28 | Atravessa o chão |
| Múmia Sacerdote | 180 | 50 | 18 | 38 | Lenta, golpe em área, amaldiçoa |
| **Diabrete de Cinzas (demônio)** | 100 | 52 | 12 | 34 | Voa e cospe bolas de fogo |
| Enxame de Escaravelhos | 15 cada | 30 | 0 | 3 | Dezenas de uma vez, devoram |
| **Elite: Naja Colossal** | 400 | 58 | 22 | 110 | Serpente gigante, bote e veneno |

### Mundo 5: Picos do Lamento
- **Tema:** neve, mortos congelados, cachoeiras de gelo, vento uivando.
- **Mecânica:** chão escorregadio, vento que empurra, avalanche (5-3, perseguição).
- **Fases:** 5-1 Passagem dos Congelados, 5-2 Cachoeira Morta, 5-3 Avalanche, 5-4 Ninho do Wyrm (chefe).
- **Nível esperado:** 17.

| Criatura | HP | ATK | DEF | XP | Comportamento |
|---|---|---|---|---|---|
| Lobo Gélido | 150 | 55 | 16 | 34 | Ataca em matilha |
| Cadáver Explosivo | 100 | 60 | 8 | 32 | Corre até você e explode |
| Caçador Congelado | 120 | 58 | 10 | 36 | Arqueiro, flechas de gelo |
| Yeti Dilacerador | 260 | 62 | 24 | 48 | Pula, agarra e rasga |
| **Demônio da Geada (demônio)** | 160 | 64 | 18 | 44 | Cria blocos de gelo e congela o chão |
| **Elite: Gigante de Gelo** | 500 | 70 | 30 | 130 | Arremessa pedaços de gelo |

### Mundo 6: Forja do Abismo
- **Tema:** cidadela flutuante de ferro e sangue, forjas alimentadas por almas, correntes, lava.
- **Mecânica:** plataformas móveis, lasers temporizados, ventiladores, trilhos.
- **Fases:** 6-1 Docas de Ferro, 6-2 Torres de Engrenagem, 6-3 Trilho das Almas (mini-chefe Colosso de Almas), 6-4 Altar de Malachar (chefe).
- **Nível esperado:** 21.

| Criatura | HP | ATK | DEF | XP | Comportamento |
|---|---|---|---|---|---|
| Soldado de Almas | 220 | 68 | 28 | 45 | Armadura com alma presa, escudo frontal |
| Drone de Alma | 140 | 64 | 10 | 40 | Voa, dispara raio |
| Torre de Ossos | 200 | 75 | 30 | 50 | Fixa, canhão de crânios |
| **Demônio Forjador (demônio)** | 260 | 78 | 26 | 58 | Martelo, derruba lava |
| **Mini-chefe: Colosso de Almas** | 600 | 85 | 38 | 150 | Gigante de ferro com almas gritando dentro |

### Mundo 7: O Abismo
- **Tema:** inferno aberto sob o trono, carne e pedra, rios de sangue.
- **Mecânica:** mistura de tudo, gravidade invertida em 7-2, plataformas que somem, gauntlet em 7-3.
- **Fases:** 7-1 Portões Negros, 7-2 Salão dos Ecos, 7-3 Escada de Ossos (mini-chefe Arquidiabo), 7-4 Trono do Devorador (chefe final).
- **Nível esperado:** 25 (máximo).

| Criatura | HP | ATK | DEF | XP | Comportamento |
|---|---|---|---|---|---|
| Cavaleiro Sombrio | 300 | 85 | 35 | 60 | Combo de espada, bloqueia |
| Espectro Sedento | 200 | 90 | 10 | 55 | Teleporta e drena |
| Cão do Abismo (demônio) | 240 | 88 | 25 | 58 | Rápido, deixa trilha de fogo |
| Legionário Infernal (demônio) | 340 | 92 | 38 | 70 | Lança longa, formação em grupo |
| Gigante Corrompido | 450 | 95 | 40 | 90 | Soca o chão, onda de choque |
| **Mini-chefe: Arquidiabo Ceifador** | 700 | 100 | 45 | 200 | Foice, invoca legionários |

Todas as criaturas são descritas em dados (`criaturas.csv`), com uma lista de comportamentos reutilizáveis (andar, voar, pular, perseguir, atirar, teleportar, explodir).

---

## 5. Controles (PSP)

| Botão | Ação |
|---|---|
| D-pad / Analógico | Mover |
| X | Pular (segurar = mais alto). Baixo + X = descer de plataformas finas |
| Quadrado | Ataque básico (Cima + Quadrado = mirar para cima: Caçador e Mago) |
| Baixo + Quadrado | **Execução** (perto de inimigo atordoado ou quase morto) |
| Triângulo | Habilidade A |
| Círculo | Habilidade B |
| L | Ação de classe (aparar, esquiva, piscar...) |
| R | Habilidade Final (barra de Fúria cheia) |
| Start | Pausa e menu |
| Select | Menu rápido de itens |

### Física inicial (a ajustar)
- Tile 16x16 px, herói 16x32 px.
- Velocidade máxima: 120 px/s (multiplicador por classe: Espadachim 1.0, Mago 0.95, Caçador 1.0, Guardião 0.85, Assassino 1.15, Necromante 0.95).
- Aceleração 600 px/s², atrito 800 px/s².
- Pulo: velocidade inicial 330 px/s, gravidade 900 px/s² (altura cerca de 60 px). Soltar o botão corta o pulo.
- Queda máxima: 400 px/s.
- Coyote time 0,1 s. Buffer de pulo 0,1 s.
- Invulnerabilidade após dano: 1 s, com recuo.

---

## 6. Atributos

### 6.1 Atributos
| Atributo | Função |
|---|---|
| **HP (Vida)** | A 0, você morre |
| **MP (Mana)** | Gasta nas habilidades |
| **ATK** | Força física (armas, flechas, pisão) |
| **MAG** | Poder mágico |
| **DEF** | Defesa |
| **Crítico** | Chance de golpe crítico (padrão 5%, dano x1,5) |

### 6.2 Herói (Mundo 1)
Antes de escolher a classe, Kai é o "Herói":
- Nível 1: HP 90, MP 30, ATK 10, MAG 5, DEF 7.
- Crescimento por nível: HP +10, MP +3, ATK +2, MAG +1, DEF +1.
- Só ataque básico (golpe de espada x1.0). Sem habilidades.

Ao escolher a classe, o **nível é mantido** e os atributos são recalculados: `base da classe + crescimento * (nível - 1)`.

### 6.3 Nível e experiência
- Nível máximo: **25**.
- XP para o próximo nível: `40 + 20 * (nível - 1)`. Total até o nível 25: 6480.
- Ao subir de nível: HP e MP restaurados por completo.
- **Pontos de Habilidade:** 1 por nível a partir do 5 (21 no total).

### 6.4 Atributos por classe
| Classe | HP | MP | ATK | MAG | DEF | Crescimento por nível (HP/MP/ATK/MAG/DEF) |
|---|---|---|---|---|---|---|
| Espadachim | 100 | 30 | 12 | 4 | 8 | +12 / +3 / +2 / +1 / +2 |
| Mago | 70 | 80 | 5 | 14 | 4 | +7 / +6 / +1 / +3 / +1 |
| Caçador | 85 | 45 | 10 | 6 | 6 | +9 / +4 / +2 / +1 / +1 |
| Guardião | 130 | 20 | 10 | 2 | 14 | +16 / +2 / +2 / +1 / +3 |
| Assassino | 80 | 40 | 11 | 5 | 5 | +8 / +4 / +2 / +1 / +1 |
| Necromante | 75 | 70 | 6 | 13 | 5 | +8 / +5 / +1 / +3 / +1 |

(Valores no nível 1.)

### 6.5 Atributos no nível 25 (sem equipamento)
| Classe | HP | MP | ATK | MAG | DEF |
|---|---|---|---|---|---|
| Espadachim | 388 | 102 | 60 | 28 | 56 |
| Mago | 238 | 224 | 29 | 86 | 28 |
| Caçador | 301 | 141 | 58 | 30 | 30 |
| Guardião | 514 | 68 | 58 | 26 | 86 |
| Assassino | 272 | 136 | 59 | 29 | 29 |
| Necromante | 267 | 190 | 30 | 85 | 29 |

### 6.6 Fórmulas
- **Dano do jogador:** `max(1, (ATK ou MAG) * multiplicador * 100 / (100 + DEF_inimigo)) * aleatório(0.95 a 1.05)`. Crítico x1,5.
- **Dano recebido:** `max(1, ATK_inimigo * 100 / (100 + DEF_jogador))`.
- **Pisão:** dano `ATK * 0.8` e você quica. Guardião x1,5. Não funciona em inimigos com espinhos.
- **Regeneração de MP:** 1 MP/s (Mago: 2,5 MP/s).
- **Barra de Fúria (0 a 100):** +3 por golpe, +10 por morte, +15 por execução, +25 por Cinza Sagrada. Zera ao usar a Habilidade Final.

### 6.7 Dificuldade
- **Fácil:** dano recebido -30%.
- **Normal:** valores base.
- **Brutal (opcional):** dano recebido +30%, sem fogueiras no meio da fase.

---

## 7. Classes

Todas têm: ataque básico (sem custo), Habilidade A (Triângulo), Habilidade B (Círculo), Ação de classe (L), Habilidade Final (R), um passivo e uma habilidade de exploração.

### 7.1 Espadachim
Corpo a corpo, equilibrado, combo contínuo.

| Slot | Nome | Efeito | MP | Recarga |
|---|---|---|---|---|
| Básico | Corte Triplo | 3 golpes: x1.0 / x1.0 / x1.4 (o 3.º arremessa o inimigo) | 0 | n/a |
| A | Investida Cortante | Avança 120 px, x1.5 ATK, invulnerável durante a investida | 8 | 2 s |
| B | Redemoinho de Aço | Giro, x2.0 ATK, atinge os dois lados | 14 | 4 s |
| L | Aparar | Janela de 0,2 s. Se acertar, devolve projéteis e recupera 5 MP | 0 | 1 s |
| Final | Tempestade de Lâminas | 8 golpes de x0.55 ATK ao redor (total x4.4), 2 s | n/a | n/a |
| Passivo | Mestre do Combo | +10% ATK por golpe seguido sem dano, até +30% | | |
| Exploração | Cortador | Corta cordas, teias e cipós | | |

### 7.2 Mago
À distância, frágil, muita mana.

| Slot | Nome | Efeito | MP | Recarga |
|---|---|---|---|---|
| Básico | Projétil Arcano | x0.8 MAG, cadência lenta (0,5 s) | 0 | n/a |
| A | Chama Infernal | x1.6 MAG, explosão pequena e queimadura (5% MAG/s por 3 s) | 6 | 1 s |
| B | Nova Gélida | x1.2 MAG ao redor, congela 2 s (congelado leva +50% de dano) | 12 | 4 s |
| L | Piscar | Teleporte de 96 px na direção apertada | 5 | 1 s |
| Final | Chuva de Meteoros | 6 meteoros de x1.5 MAG cada pela tela | n/a | n/a |
| Passivo | Fluxo de Mana | Regenera 2,5 MP/s | | |
| Exploração | Acender | Acende tochas e queima barreiras de espinhos | | |

### 7.3 Caçador
Alcance e precisão, mira em 3 direções.

| Slot | Nome | Efeito | MP | Recarga |
|---|---|---|---|---|
| Básico | Disparo Rápido | x0.9 ATK. Segurar o botão carrega até x1.6 ATK em 1 s. Mira: frente, diagonal, cima | 0 | n/a |
| A | Tiro Triplo | 3 flechas em leque, x0.8 ATK cada | 7 | 2 s |
| B | Chuva de Flechas | 5 flechas x0.7 ATK numa área acima do alvo | 12 | 4 s |
| L | Salto Mortal | Pulo para trás com 0,3 s de invulnerabilidade e uma flecha | 0 | 1,5 s |
| Final | Flecha do Dragão | Raio perfurante x4.0 ATK, atravessa tudo na linha | n/a | n/a |
| Passivo | Foco do Caçador | Parado por 1 s, a próxima flecha dá +25% de dano | | |
| Exploração | Tiro Distante | Aciona alavancas distantes e corta cordas altas | | |

### 7.4 Guardião
Tanque lento, defesa alta, controle.

| Slot | Nome | Efeito | MP | Recarga |
|---|---|---|---|---|
| Básico | Golpe de Martelo | x1.2 ATK, lento, recuo forte | 0 | n/a |
| A | Golpe de Escudo | x1.3 ATK e atordoa 1,5 s | 8 | 3 s |
| B | Esmagar o Chão | x2.2 ATK em área, onda de choque, quebra blocos rachados | 15 | 5 s |
| L (segurar) | Escudo | Bloqueia 80% do dano frontal (inclusive projéteis). Anda devagar | 2/s | n/a |
| Final | Fortaleza | 6 s invulnerável e provoca os inimigos. No fim, explosão x2.5 ATK | n/a | n/a |
| Passivo | Pele de Ferro | -15% de dano recebido. Pisão x1,5. Sem pulo duplo, pulo -10% | | |
| Exploração | Quebra-Muros | Quebra paredes rachadas e blocos de pedra | | |

### 7.5 Assassino
Rápido, ágil, crítico alto.

| Slot | Nome | Efeito | MP | Recarga |
|---|---|---|---|---|
| Básico | Adagas Gêmeas | 2 golpes rápidos de x0.7 ATK, cadência alta | 0 | n/a |
| A | Passo Sombrio | Teleporta para as costas do inimigo mais próximo e esfaqueia: x1.8 ATK (x2.5 pelas costas) | 6 | 3 s |
| B | Lâminas Envenenadas | 3 facas x0.8 ATK com veneno (4% ATK/s por 4 s) | 10 | 3 s |
| L | Rolamento | Rola com 0,4 s de invulnerabilidade | 0 | 1 s |
| Final | Marca da Morte | Marca todos os inimigos da tela. 3 s depois, cada um leva x3.0 ATK | n/a | n/a |
| Passivo | Pés Leves | Pulo duplo, +15% velocidade, +15% crítico (crítico do Assassino x2.0) | | |
| Exploração | Escalada e Armadilhas | Alcança plataformas altas e desarma armadilhas | | |

### 7.6 Necromante
Invocador sombrio. Corpo frágil, força em número. Luta com mortos-vivos e vive de cadáveres.

**Regras dos mortos:**
- Todo inimigo comum morto deixa um **cadáver** por 10 s (máximo 3 na tela). Algumas habilidades usam cadáveres.
- Máximo de **3 esqueletos** ao mesmo tempo. Eles seguem o jogador e atacam o inimigo mais próximo (alcance 80 px).
- Esqueleto: HP `40 + 3 * MAG`, ATK `0.6 * MAG`, dura 15 s ou até morrer. O XP dos abates vai para o jogador.
- IA simples (seguir e atacar), com limite de 8 mortos-vivos ao mesmo tempo para caber no orçamento do PSP.

| Slot | Nome | Efeito | MP | Recarga |
|---|---|---|---|---|
| Básico | Garra Espectral | Mãos de espectro, alcance 48 px, x0.9 MAG. Cada acerto devolve 1 MP | 0 | n/a |
| A | Levantar Esqueleto | Invoca 1 esqueleto (máx. 3). Se houver cadáver por perto, ele é consumido e o esqueleto nasce com o dobro de HP | 10 | 2 s |
| B | Explosão de Cadáver | Detona o cadáver ou esqueleto mais próximo: x2.5 MAG em área (o esqueleto detonado morre). Sem alvo, lança um projétil fraco de x1.0 MAG | 12 | 3 s |
| L | Troca de Almas | Troca de lugar com o esqueleto mais próximo (fuga e reposicionamento) | 4 | 1 s |
| Final | Exército dos Mortos | Invoca 8 esqueletos por 10 s, cada um com ataque de x1.2 MAG. O jogador fica invulnerável por 1 s ao conjurar | n/a | n/a |
| Passivo | Colheita de Almas | Cada inimigo morto devolve 3 MP e 2% do HP. Esqueleto morto devolve 5 MP | | |
| Exploração | Chamado dos Mortos | Esqueletos acionam placas de pressão e passam por frestas estreitas. Cadáveres especiais "contam" dicas e segredos | | |

**Fraquezas:** DEF baixa, pisão fraco (x0.5), depende de mana para invocar e de ter alvo para detonar.

### 7.7 Pontos de Habilidade
No menu de pausa > Habilidades, cada ponto melhora Habilidade A, Habilidade B ou Habilidade Final:
- Rank 1 (base), Rank 2 (+20% de dano, -10% de custo), Rank 3 (+40% de dano, -20% de custo).
- Custo: Rank 2 = 3 pontos, Rank 3 = 5 pontos (8 por habilidade, 24 para as três).
- Com 21 pontos não dá para maximizar as três habilidades numa partida só, o que incentiva escolhas e uma segunda partida com outra classe.

### 7.8 Rotas secretas
Cada mundo, do 2 ao 7, tem pelo menos uma rota que só se abre com uma habilidade de **Exploração**. No Mundo 1 o Herói ainda não tem classe, então a Lua de Sangue dele fica numa rota opcional que qualquer personagem alcança. A **Lua de Sangue** de cada mundo é acessível por **todas** as seis classes, por rota própria ou compartilhada, para que qualquer classe possa chegar às 7 Luas e ao Final Destruição.

---

## 8. Execução, itens, loja e morte

### Execução
Quando um inimigo comum está **atordoado** ou com **15% de HP ou menos**, Baixo + Quadrado perto dele executa:
- Animação curta e violenta (0,6 s, jogador invulnerável).
- Recupera 5% do HP e +15 de Fúria.
- Não funciona em chefes, mas o **último golpe de cada chefe** é uma execução em cena (exceto Malachar, que morre no próprio ataque final).

### Itens nas fases
| Item | Efeito |
|---|---|
| Moeda | Dinheiro. Cai de blocos e de inimigos |
| Carne Seca | +30 HP |
| Frasco de Sangue | +50% HP |
| Fragmento de Alma | +20 MP |
| Cinza Sagrada | +25 na barra de Fúria |
| Coração Negro | +20 HP máximos (2 escondidos por mundo, 14 no total) |
| Lua de Sangue | Colecionável (7 no total). Define o final |
| Fogueira | Ponto de reinício e recuperação |

### Forja do Brom (loja)
| Categoria | Níveis | Efeito por nível | Custo (moedas) |
|---|---|---|---|
| Arma | 1 a 5 | +8% ATK e MAG | 100 / 250 / 500 / 900 / 1500 |
| Armadura | 1 a 5 | +4 DEF | 100 / 250 / 500 / 900 / 1500 |
| Amuleto | 1 a 3 | +10 MP máximos | 200 / 500 / 1000 |
| Carne Seca | máx. 5 | Usável pelo Select | 20 |
| Elixir | máx. 5 | +40 MP | 30 |

### Morte
- HP em 0: tela **VOCÊ MORREU**, com frase sorteada, e as opções TENTAR DE NOVO (última fogueira) ou VOLTAR AO MAPA.
- Sem vidas limitadas e sem perda de XP. As moedas pegas depois da última fogueira se perdem.

---

## 9. Chefes

| # | Chefe | Mundo | HP | ATK | DEF | Recompensa |
|---|---|---|---|---|---|---|
| 1 | **Gorrak, o Javali de Ossos** | 1 | 400 | 18 | 8 | Estilhaço da Terra, 150 XP |
| 2 | **Velha Raiz, a Mãe Podre** | 2 | 900 | 28 | 14 | Estilhaço da Vida, 300 XP |
| 3 | **Vitreia, a Rainha de Vidro** | 3 | 1500 | 40 | 22 | Estilhaço da Luz, 500 XP |
| 4 | **Sethrak, o Faraó Profano** | 4 | 2400 | 52 | 20 | Estilhaço do Fogo, 700 XP |
| 5 | **Glacivor, o Wyrm Congelante** | 5 | 3500 | 62 | 28 | Estilhaço da Geada, 900 XP |
| 6 | **Malachar, o Arquimago Caído** | 6 | 5000 | 72 | 35 | Estilhaço da Tempestade, 1200 XP |
| 7 | **Vhal'Zorath, o Devorador de Reinos** | 7 | 9000 | 90 | 42 | Final do jogo |

### Padrões de ataque
1. **Gorrak:** investida em linha (com aviso), pisada que derruba rochas. Abaixo de 50% de HP, investidas encadeadas. Ossos do javali se soltam e viram projéteis.
2. **Velha Raiz:** raízes batendo no chão, bombas de sementes que invocam Roseiras Carniceiras. Ponto fraco: o núcleo exposto depois de cada pancada. Fase 2: chicotes de cipó pelo chão.
3. **Vitreia:** chuva de cristais, escudo espelho (reflete projéteis quando brilha: use corpo a corpo). Fase 2: dois clones, só a real recebe dano.
4. **Sethrak:** tempestade de areia, invoca Múmias, enxame de escaravelhos. Fase 2: voa em cima do sarcófago e deixa cair pilares. Chama Diabretes.
5. **Glacivor:** sopro de gelo (chão escorregadio), varredura de cauda, mergulho. Fase 2: nevasca que empurra o jogador. Congelados do cenário acordam.
6. **Malachar:** 3 fases.
   - Fase 1: magia de necromancia, invoca Soldados de Almas.
   - Fase 2: usa a forja, derruba lava e correntes.
   - Fase 3: ao ver a lanterna do Pip, ele hesita e fica vulnerável. Depois, desesperado, faz um ataque final que sacrifica a própria vida.
7. **Vhal'Zorath:** 3 fases.
   - **Fase 1:** forma humanoide gigante, garras e fogo infernal. Arena em plataformas sobre lava.
   - **Fase 2:** forma verdadeira com asas e braços extras. Chama Legionários e Cães do Abismo.
   - **Fase 3:** o Abismo se abre, a arena vira de ponta cabeça, e **os cinco Mortos que Kai não escolheu** aparecem e emprestam escudos e ataques temporários.

### Ritmo de progressão
| Após | Nível esperado |
|---|---|
| Mundo 1 | 5 |
| Mundo 2 | 8 |
| Mundo 3 | 11 |
| Mundo 4 | 14 |
| Mundo 5 | 17 |
| Mundo 6 | 21 |
| Mundo 7 | 25 |

---

## 10. Interface

### HUD
- Canto superior esquerdo: barra de HP, barra de MP, nível e barra de XP fina.
- Ícones de Habilidade A e B com recarga e custo de MP.
- Canto superior direito: moedas e barra de Fúria.
- Chefe: barra de vida grande embaixo, com o nome.

### Menus
- **Título:** NOVO JOGO, CONTINUAR, OPÇÕES, CRÉDITOS.
- **Slots de save:** 3.
- **Pausa:** CONTINUAR, HABILIDADES, EQUIPAMENTO, ITENS, OPÇÕES, SAIR PARA O MAPA.
- **Opções:** volume da música, volume dos efeitos, dificuldade, sangue (ligado/desligado).

### Diálogos
- Caixa de texto embaixo, com retrato, texto letra por letra, X para avançar.
- Falas em arquivos de texto por cena (`dialogo/*.txt`), UTF-8.

---

## 11. Parte técnica

### 11.1 Linguagem e ferramentas
- **C++17**, GCC do **pspdev**.
- Estilo conservador: **sem exceptions** (`-fno-exceptions`), **sem RTTI** (`-fno-rtti`), sem iostream, STL só `std::vector` e `std::array` (com `reserve`), pouca alocação dinâmica durante o jogo.
- Build com **CMake**, usando `psp-cmake` e `create_pbp_file(...)` para gerar o `EBOOT.PBP`.
- CPU a 333 MHz (`scePowerSetClockFrequency(333, 333, 166)`).

### 11.2 Bibliotecas
| Uso | Escolha | Alternativa |
|---|---|---|
| Janela, entrada, tempo | **SDL2** (porte para PSP) | PSPSDK direto |
| Imagens | SDL2_image (PNG) | stb_image + sceGu |
| Áudio | SDL2_mixer (OGG/WAV) | libvorbis / audiolib |
| Fases | Formato de texto próprio | Tiled (TMX) |

Primeiro passo (M0): confirmar no Actions que o SDL2 do pspdev compila, abre uma janela no PPSSPP e toca um OGG com o SDL2_mixer. Se houver problema, usar a alternativa da tabela (sceGu + stb_image para imagens, libvorbis / audiolib para áudio).

### 11.3 Textos em português
- Todos os textos ficam em arquivos UTF-8 (`textos_ptbr.txt`, `dialogo/*.txt`), nunca no código.
- **Fonte bitmap própria** com glifos para acentos e cedilha (á à â ã é ê í ó ô õ ú ç e maiúsculas), mapeados do UTF-8 para índices da fonte.
- O código só usa chaves de texto (`TXT_MORTE`, `TXT_NOVO_JOGO`...).

### 11.4 Memória e gráficos
- PSP-1000 tem 32 MB de RAM. **Alvo: menos de 20 MB** de uso.
- Spritesheets em potências de 2 (256x256 ou 512x512), PNG 8 bits com paleta.
- Cada mundo tem seu próprio tileset (carrega e descarrega ao entrar). Criaturas exclusivas por mundo facilitam isso: o sprite sheet de um mundo só vive enquanto o mundo está ativo.
- Fundos em paralaxe de 2 camadas. Partículas de sangue em pool fixo (sem alocação).
- Passo de tempo fixo de 1/60 s.

### 11.5 Arquitetura

```
Game
 ├── Estados: Boot, Titulo, Slots, Mapa, Provacao (escolha da classe), Fase,
 │            Pausa, Dialogo, Loja, Morte, Final
 ├── Mundo: Tilemap, Camera, Entidades
 │     ├── Entidade (base): posição, velocidade, hitbox
 │     ├── Jogador (+ ClasseDef dirigido por dados)
 │     ├── Criatura (+ CriaturaDef + comportamentos)
 │     ├── Chefe (+ máquina de fases)
 │     ├── Projetil, Item, Armadilha, Plataforma
 ├── Sistemas: Fisica (AABB com tiles), Combate (hitbox/hurtbox, dano, execução),
 │             Habilidades (recarga, MP), Particulas (sangue), UI, Audio, Save
 └── Dados: classes.csv, habilidades.csv, criaturas.csv, chefes.csv, itens.csv,
            fases/*.map, textos_ptbr.txt, dialogo/*.txt
```

Princípio: **tudo que é número ou texto fica em arquivo**, para ajustar sem mexer no motor.

### 11.6 Formato das fases (ASCII, fácil de editar no celular)

```
# 1-1.map
nome=Vilarejo em Cinzas
tileset=campos
musica=campos.ogg
tamanho=200x17
fogueira=96,10
---
(17 linhas com os tiles em caracteres)
---
C rato_peste 20 10
C corvo 45 6
I moeda 12 9
I lua_sangue 150 3
```

Legenda de tiles: `.` vazio, `#` bloco sólido, `=` plataforma fina, `^` espinhos, `~` água, `B` bloco de moeda, `X` bloco rachado (Guardião), `V` cipó (Espadachim), etc.

### 11.7 Save
- Arquivo `save<slot>.dat` na pasta do jogo, obtida do diretório do EBOOT (`argv[0]`), nunca fixa. No PPSSPP costuma ser `ms0:/PSP/GAME/SevenShards/`.
- Conteúdo: versão, checksum, nome, classe, nível, XP, atributos, pontos de habilidade, moedas, equipamento, mundos e fases concluídos, Luas de Sangue, Corações Negros, tempo de jogo, escolha do Pacto.
- Salva na fogueira, ao concluir a fase e ao sair.

### 11.8 Estrutura do repositório

```
seven-shards-psp/
├── CMakeLists.txt
├── README.md
├── docs/
│   └── SEVEN_SHARDS_DESIGN.md
├── src/                  (código C++)
├── assets/
│   ├── gfx/              (PNG)
│   ├── audio/            (OGG/WAV)
│   ├── fases/            (.map)
│   ├── dados/            (.csv)
│   └── textos/           (.txt)
├── tools/                (scripts de placeholder e conversão)
└── .github/workflows/build.yml
```

### 11.9 Build no GitHub Actions
Imagem Docker oficial `ghcr.io/pspdev/pspdev:latest`. Fluxo:

1. Checkout.
2. `psp-cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`.
3. `cmake --build build -j`.
4. Empacotar em `PSP/GAME/SevenShards/` (EBOOT.PBP + assets).
5. Guardar como artefato `SevenShards-PSP`.
6. Em tags `v*`, criar zip e publicar na Release do GitHub.

Esboço (será validado na M0):

```yaml
name: Build PSP
on:
  push:
    branches: [main]
    tags: ['v*']
  pull_request:
  workflow_dispatch:

jobs:
  build:
    runs-on: ubuntu-latest
    container: ghcr.io/pspdev/pspdev:latest
    steps:
      - uses: actions/checkout@v4
      - run: psp-cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
      - run: cmake --build build -j
      - run: |
          mkdir -p dist/PSP/GAME/SevenShards
          cp build/EBOOT.PBP dist/PSP/GAME/SevenShards/
          cp -r assets dist/PSP/GAME/SevenShards/assets
      - uses: actions/upload-artifact@v4
        with:
          name: SevenShards-PSP
          path: dist
```

### 11.10 Testar no PPSSPP Gold (Android)
1. Baixar o artefato (zip) do GitHub Actions no celular.
2. Extrair a pasta `SevenShards` (com `EBOOT.PBP` e `assets`).
3. No PPSSPP: aba **Jogos**, navegar até a pasta e tocar no `EBOOT.PBP`.
4. Configurações: frameskip desligado, controles na tela com os botões do PSP.

### 11.11 Arte e áudio
- **Placeholders gerados por script** (formas coloridas e tiles simples) para o jogo ficar jogável antes da arte final.
- Troca progressiva por pixel art própria ou de packs livres (CC0 / licença que permita uso), conferindo sempre a licença.
- Visual sombrio: paletas dessaturadas, vermelho de sangue como cor de destaque.
- Música: loops curtos em OGG, um tema por mundo, um para chefes, um para o menu, um para o final. Efeitos em WAV (golpes, sangue, grito, fogueira).

### 11.12 Riscos
| Risco | Mitigação |
|---|---|
| SDL2 no PSP dar problema | M0 valida cedo. Plano B com sceGu |
| Estouro de memória | Tilesets e criaturas por mundo, paletas, medir cedo |
| Escopo grande | Mundo 1 completo primeiro (fatia vertical) |
| Acentos na fonte | Fonte bitmap própria com Latin-1, testada no M1 |
| Arte inexistente | Placeholders e packs livres |
| Equilíbrio das classes | Dados em CSV, ajuste rápido, testes por classe |

---

## 12. Roadmap

| Marco | Entrega |
|---|---|
| **M0** | Repositório, CMake, workflow do GitHub Actions, janela abrindo e um OGG tocando no PPSSPP, EBOOT.PBP no artefato |
| **M1** | Jogador andando e pulando num tilemap com colisão e câmera. Fonte com acentos |
| **M2** | Combate base: hitbox, criaturas simples, HP, dano, pisão, sangue, HUD |
| **M3** | Mundo 1 completo (3 fases + Gorrak), moedas, fogueiras, nível, XP, tela VOCÊ MORREU |
| **M4** | Mapa do mundo, menus, diálogos, save |
| **M5** | Mundo 2, Provação dos Mortos e as 6 classes jogáveis |
| **M6** | Habilidades, MP, Fúria, execução, pontos de habilidade e loja |
| **M7** | Mundos 3, 4 e 5 com mecânicas, criaturas e chefes |
| **M8** | Mundos 6 e 7, Malachar, Vhal'Zorath, finais |
| **M9** | Luas de Sangue, os 3 finais, polimento, equilíbrio, áudio |
| **M10** | Release v1.0 no GitHub |

Cada marco termina com um artefato jogável no PPSSPP.

---

## 13. Decisões tomadas (podem mudar)
- Chefe final é um demônio (Vhal'Zorath); Malachar é o chefe do Mundo 6.
- Classe **definitiva** por partida. Novo jogo permite outra classe.
- Combate com botão de ataque, pisão e execução.
- Nível máximo 25, sem vidas limitadas, sem perda de XP ao morrer.
- 3 finais, com decisão antes do chefe final.
- Português do Brasil em todo o jogo. Só o título em inglês.
- Sem conteúdo sexual explícito. Violência e palavrões liberados.
- 6 classes: Espadachim, Mago, Caçador, Guardião, Assassino e Necromante.
