#include "jogador.hpp"
#include <cmath>

namespace ss {

static inline int piso(float v) { return (int)std::floor(v); }
static inline void dec(float& t) { if (t > 0) { t -= DT; if (t < 0) t = 0; } }

Rect Jogador::caixaAtaque() const {
    const float w = 22, h = 22;
    return dir > 0 ? Rect{x + LARG, y + 4, w, h} : Rect{x - w, y + 4, w, h};
}

void Jogador::ferir(int dirEmpurrao) {
    invul = cfg.invul;
    knockT = 0.2f;
    vx = dirEmpurrao * 110.0f;
    vy = -160.0f;
    noChao = false;
    ataqueT = 0;
}

bool Jogador::sobrePlataformaFina(const Mapa& m) const {
    int ty = piso((y + ALT + 1) / TILE);
    int tx0 = piso(x / TILE), tx1 = piso((x + LARG - 0.01f) / TILE);
    bool fina = false;
    for (int tx = tx0; tx <= tx1; ++tx) {
        if (m.solido(tx, ty)) return false;
        if (m.plataforma(tx, ty)) fina = true;
    }
    return fina;
}

void Jogador::atualizar(const Entrada& e, const Mapa& m, std::vector<Ponto>& batidas) {
    dec(invul); dec(ataqueT); dec(cooldown); dec(descerT); dec(knockT);
    if (noChao) coyote = cfg.coyote; else dec(coyote);
    if (e.puloPress) buffer = cfg.buffer; else dec(buffer);

    // --- horizontal ---
    float eixo = 0;
    if (knockT <= 0) { if (e.esq) eixo -= 1; if (e.dir) eixo += 1; }
    const float vmax = cfg.velMax * multVel;
    if (eixo != 0) {
        vx += eixo * cfg.acel * DT;
        vx = limitar(vx, -vmax, vmax);
        dir = eixo > 0 ? 1 : -1;
    } else if (knockT <= 0) {
        float a = cfg.atrito * DT;
        if (vx > a) vx -= a; else if (vx < -a) vx += a; else vx = 0;
    }

    // --- ataque ---
    if (e.ataquePress && cooldown <= 0 && knockT <= 0) {
        ataqueT = 0.22f;
        cooldown = 0.35f;
        golpeId++;
    }

    // --- pulo ---
    if (e.baixo && e.puloPress && noChao && sobrePlataformaFina(m)) {
        descerT = 0.25f; noChao = false; coyote = 0; buffer = 0;
    } else if (buffer > 0 && coyote > 0) {
        vy = -cfg.pulo; buffer = 0; coyote = 0; noChao = false; cortouPulo = false;
    }
    if (!e.pulo && vy < 0 && !cortouPulo) { vy *= 0.45f; cortouPulo = true; }

    vy += cfg.gravidade * DT;
    if (vy > cfg.quedaMax) vy = cfg.quedaMax;

    x += vx * DT;
    resolverX(m);

    float yAnt = y;
    y += vy * DT;
    resolverY(m, yAnt, batidas);
}

void Jogador::resolverX(const Mapa& m) {
    int ty0 = piso(y / TILE), ty1 = piso((y + ALT - 0.01f) / TILE);
    int tx0 = piso(x / TILE), tx1 = piso((x + LARG - 0.01f) / TILE);
    for (int ty = ty0; ty <= ty1; ++ty)
        for (int tx = tx0; tx <= tx1; ++tx)
            if (m.solido(tx, ty)) {
                if (vx > 0)      x = tx * TILE - LARG;
                else if (vx < 0) x = (tx + 1) * TILE;
                else continue;
                vx = 0;
            }
}

void Jogador::resolverY(const Mapa& m, float yAnt, std::vector<Ponto>& batidas) {
    noChao = false;
    int tx0 = piso(x / TILE), tx1 = piso((x + LARG - 0.01f) / TILE);

    if (vy >= 0) {
        int ty = piso((y + ALT) / TILE);
        bool pousou = false;
        for (int tx = tx0; tx <= tx1; ++tx) {
            if (m.solido(tx, ty)) { pousou = true; break; }
            if (m.plataforma(tx, ty) && descerT <= 0 && yAnt + ALT <= ty * TILE + 0.5f) { pousou = true; break; }
        }
        if (pousou) {
            y = ty * TILE - ALT;
            vy = 0;
            noChao = true;
            cortouPulo = false;
        }
    } else {
        int ty = piso(y / TILE);
        float centro = x + LARG / 2;
        int melhor = -1; float distMelhor = 1e9f;
        for (int tx = tx0; tx <= tx1; ++tx)
            if (m.solido(tx, ty)) {
                float d = std::fabs(tx * TILE + TILE / 2 - centro);
                if (d < distMelhor) { distMelhor = d; melhor = tx; }
            }
        if (melhor >= 0) {
            y = (ty + 1) * TILE;
            vy = 0;
            batidas.push_back({melhor, ty});
        }
    }
}

}  // namespace ss
