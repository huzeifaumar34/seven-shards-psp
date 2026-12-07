#!/usr/bin/env python3
"""Gera assets/fases/1-1.map (Vilarejo em Cinzas). Rode da raiz do repositório."""
W, H = 200, 17
g = [['.'] * W for _ in range(H)]
ents = []

def put(x, y, c):
    g[y][x] = c

# chão (linhas 14 a 16), com poços
pocos = [(32, 34), (62, 64), (104, 112), (148, 150), (170, 172)]
for x in range(W):
    if any(a <= x <= b for a, b in pocos):
        continue
    for y in (14, 15, 16):
        put(x, y, '#')

# ruína de casa
for x in (14, 15):
    for y in (12, 13):
        put(x, y, '#')
# blocos de moeda
for x in (22, 23, 24):
    put(x, 10, 'B')
# plataforma 1
for x in range(40, 45):
    put(x, 11, '=')
# espinhos
for x in (50, 51):
    put(x, 13, '^')
# escada de blocos (alturas 1,2,3,3,2,1)
for x, h in zip(range(68, 74), (1, 2, 3, 3, 2, 1)):
    for k in range(h):
        put(x, 13 - k, '#')
# plataformas sobre o poço grande
for x in (105, 106):
    put(x, 12, '=')
for x in (109, 110):
    put(x, 11, '=')
# ruínas e caminho até o Coração Negro
for y in (11, 12, 13):
    put(120, y, '#')
for x in range(122, 126):
    put(x, 11, '=')
for x in range(128, 131):
    put(x, 11, '=')
for x in range(131, 135):
    put(x, 8, '=')
put(118, 10, 'B'); put(119, 10, 'B')
# espinhos 2
for x in (140, 141, 142):
    put(x, 13, '^')
# plataforma 2 e blocos
for x in range(152, 156):
    put(x, 11, '=')
for x in (160, 161, 162):
    put(x, 10, 'B')
for y in (12, 13):
    put(165, y, '#')

start = (3, 13)
campfire = (96, 13)

# criaturas (x, linha 13 = em cima do chão)
for x in (28, 46, 55, 85, 90, 115, 138, 145, 156, 176, 188):
    ents.append(('C', 'rato_peste', x, 13))
for x in (58, 127, 160):
    ents.append(('C', 'espantalho', x, 13))

# moedas
def coins(xs, y):
    for x in xs:
        ents.append(('I', 'moeda', x, y))
coins(range(8, 13), 12)
coins(range(21, 26), 9)
coins(range(40, 45), 10)
coins(range(49, 53), 11)
coins(range(62, 65), 11)
coins(range(105, 107), 11)
coins(range(109, 111), 10)
coins(range(122, 126), 10)
coins((131, 132, 134), 7)
coins(range(152, 156), 10)
coins(range(176, 182), 12)
ents.append(('I', 'carne_seca', 178, 13))
ents.append(('I', 'coracao_negro', 133, 7))
ents.append(('I', 'fim', 194, 13))

# vira texto (remove moedas que caíram dentro de tiles sólidos)
def livre(x, y):
    return g[y][x] in '.'
ents = [e for e in ents if e[0] == 'C' or livre(e[2], e[3])]

out = []
out.append('# 1-1.map  (gerado por tools/gerar_mapa_1_1.py)')
out.append('nome=Vilarejo em Cinzas')
out.append('tileset=campos')
out.append('musica=campos.ogg')
out.append(f'tamanho={W}x{H}')
out.append(f'inicio={start[0]},{start[1]}')
out.append(f'fogueira={campfire[0]},{campfire[1]}')
out.append('---')
out += [''.join(r) for r in g]
out.append('---')
out += [f'{t} {n} {x} {y}' for t, n, x, y in ents]
open('assets/fases/1-1.map', 'w', encoding='utf-8').write('\n'.join(out) + '\n')
print('1-1.map gerado:', len(ents), 'entidades')
