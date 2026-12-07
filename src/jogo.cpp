#include "jogo.hpp"
#include <cmath>
#include <cstdio>

namespace ss {

static inline int piso(float v) { return (int)std::floor(v); }
static inline void dec(float& t) { if (t > 0) { t -= DT; if (t < 0) t = 0; } }

bool Jogo::iniciar(const std::string& base, const std::string& arquivoMapa) {
    base_ = base;
    arquivoMapa_ = arquivoMapa;
    if (!carregarDefs(base + "assets/dados/criaturas.csv", defs)) return false;
    if (!fase.mapa.carregar(base + arquivoMapa)) return false;
    popular();

    atr = Atributos();
    atr.recalcular(0);
    atr.hp = atr.hpMax; atr.mp = atr.mpMax;

    cpX_ = fase.mapa.inicioX * TILE + TILE / 2;
    cpY_ = (fase.mapa.inicioY + 1) * TILE;
    checkpoint_ = fase;
    jogador = Jogador();
    jogador.colocar(cpX_, cpY_);
    estado = Jogando;
    atualizarCamera(true);
    return true;
}

void Jogo::popular() {
    fase.criaturas.clear();
    fase.itens.clear();
    for (const Spawn& s : fase.mapa.spawns) {
        if (s.tipo == 'C') {
            int idx = -1;
            for (size_t i = 0; i < defs.size(); ++i) if (defs[i].nome == s.nome) idx = (int)i;
            if (idx < 0) { std::fprintf(stderr, "criatura desconhecida: %s\n", s.nome.c_str()); continue; }
            Criatura c;
            c.def = idx;
            c.w = (float)defs[idx].w; c.h = (float)defs[idx].h;
            c.x = s.x * TILE + (TILE - c.w) / 2;
            c.y = (s.y + 1) * TILE - c.h;
            c.hp = defs[idx].hp;
            fase.criaturas.push_back(c);
        } else {
            Item it; it.tipo = s.nome; it.x = s.x; it.y = s.y;
            fase.itens.push_back(it);
        }
    }
}

void Jogo::atualizarCamera(bool forcar) {
    float max = (float)(fase.mapa.largura() * TILE - TELA_L);
    if (max < 0) max = 0;
    float alvo = jogador.x + Jogador::LARG / 2 - TELA_L / 2 + jogador.dir * 24;
    alvo = limitar(alvo, 0.0f, max);
    camX = forcar ? alvo : camX + (alvo - camX) * 0.15f;
}

void Jogo::atualizar(const Entrada& e) {
    quadro++;
    dec(avisoFogueiraT); dec(subiuT);

    if (estado == Jogando) {
        atualizarJogando(e);
    } else if (estado == Morto) {
        morteT += DT;
        if (morteT > 0.6f && e.confirmaPress) reviver();
    } else if (estado == Concluida) {
        // Placeholder até o mapa do mundo (M4): reinicia a fase.
        if (e.confirmaPress) { iniciar(base_, arquivoMapa_); }
    }
}

void Jogo::reviver() {
    fase = checkpoint_;
    jogador = Jogador();
    jogador.colocar(cpX_, cpY_);
    atr.recalcular(fase.coracoes);
    atr.hp = atr.hpMax; atr.mp = atr.mpMax;
    estado = Jogando;
    morteT = 0;
    atualizarCamera(true);
}

void Jogo::ferirJogador(int atkInimigo, float origemX) {
    if (jogador.invul > 0) return;
    atr.hp -= danoRecebido(atkInimigo, atr.def);
    float centro = jogador.x + Jogador::LARG / 2;
    jogador.ferir(centro >= origemX ? 1 : -1);
    if (atr.hp < 0) atr.hp = 0;
}

void Jogo::matar(Criatura& c) {
    c.vivo = false;
    if (atr.ganharXp(defs[c.def].xp, fase.coracoes)) subiuT = 1.5f;
}

void Jogo::coletar(Item& it) {
    if (it.tipo == "moeda")              fase.moedas++;
    else if (it.tipo == "carne_seca")    atr.hp = limitar(atr.hp + 30, 0, atr.hpMax);
    else if (it.tipo == "coracao_negro") { fase.coracoes++; atr.recalcular(fase.coracoes); atr.hp = limitar(atr.hp + 20, 0, atr.hpMax); }
    else if (it.tipo == "lua_sangue")    fase.luas++;
    else if (it.tipo == "fim")           { estado = Concluida; return; }
    it.ativo = false;
}

void Jogo::atualizarJogando(const Entrada& e) {
    Mapa& m = fase.mapa;

    // --- jogador ---
    std::vector<Ponto> batidas;
    batidas.reserve(4);
    jogador.atualizar(e, m, batidas);
    for (const Ponto& p : batidas)
        if (m.tile(p.x, p.y) == 'B') { m.definir(p.x, p.y, 'b'); fase.moedas++; }

    // --- criaturas ---
    for (Criatura& c : fase.criaturas) c.atualizar(defs[c.def], jogador, m);

    // --- ataque do jogador ---
    if (jogador.atacando()) {
        Rect a = jogador.caixaAtaque();
        for (Criatura& c : fase.criaturas) {
            if (!c.vivo || c.golpeVisto == jogador.golpeId || !intersecta(a, c.caixa())) continue;
            c.golpeVisto = jogador.golpeId;
            c.hp -= danoCausado((float)atr.atk, 1.0f, defs[c.def].def, rng_);
            c.hurtT = 0.2f;
            c.vx = jogador.dir * 90.0f;
            if (c.hp <= 0) matar(c);
        }
    }

    // --- pisão e contato ---
    const Rect jb = jogador.caixa();
    for (Criatura& c : fase.criaturas) {
        if (!c.vivo) continue;
        const DefCriatura& d = defs[c.def];
        Rect cb = c.caixa();

        if (intersecta(jb, cb)) {
            float fundoAnt = jogador.y + Jogador::ALT - jogador.vy * DT;
            if (jogador.vy > 0 && fundoAnt <= cb.y + 6) {
                c.hp -= danoCausado((float)atr.atk, 0.8f, d.def, rng_);
                c.hurtT = 0.2f;
                jogador.quicar(220.0f);
                if (c.hp <= 0) matar(c);
                continue;
            }
            ferirJogador(d.atk, cb.x + cb.w / 2);
        }
        if (c.vivo && c.temFoice() && intersecta(jb, c.caixaFoice()))
            ferirJogador(d.atk, cb.x + cb.w / 2);
    }

    // --- espinhos ---
    {
        int tx0 = piso(jogador.x / TILE), tx1 = piso((jogador.x + Jogador::LARG) / TILE);
        int ty0 = piso(jogador.y / TILE), ty1 = piso((jogador.y + Jogador::ALT) / TILE);
        for (int ty = ty0; ty <= ty1; ++ty)
            for (int tx = tx0; tx <= tx1; ++tx)
                if (m.tile(tx, ty) == '^') {
                    Rect espinho = {(float)tx * TILE, (float)ty * TILE + 8, (float)TILE, 8};
                    if (intersecta(jb, espinho)) ferirJogador(DANO_ESPINHO, tx * TILE + TILE / 2.0f);
                }
    }

    // --- itens ---
    for (Item& it : fase.itens)
        if (it.ativo && intersecta(jb, it.caixa())) coletar(it);
    if (estado == Concluida) return;

    // --- fogueira ---
    if (m.fogueiraX >= 0 && !fase.fogueiraAtiva) {
        Rect f = {(float)m.fogueiraX * TILE, (float)m.fogueiraY * TILE, (float)TILE, (float)TILE};
        if (intersecta(jb, f)) {
            fase.fogueiraAtiva = true;
            atr.hp = atr.hpMax; atr.mp = atr.mpMax;
            avisoFogueiraT = 1.5f;
            cpX_ = m.fogueiraX * TILE + TILE / 2;
            cpY_ = (m.fogueiraY + 1) * TILE;
            checkpoint_ = fase;
        }
    }

    // --- poço ---
    if (jogador.y > m.altura() * TILE + 24) atr.hp = 0;

    if (atr.hp <= 0) {
        estado = Morto;
        morteT = 0;
        mortes++;
    }
    atualizarCamera(false);
}

}  // namespace ss
