#include "criatura.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace ss {

static inline int piso(float v) { return (int)std::floor(v); }
static inline void dec(float& t) { if (t > 0) { t -= DT; if (t < 0) t = 0; } }

bool carregarDefs(const std::string& caminho, std::vector<DefCriatura>& saida) {
    FILE* f = std::fopen(caminho.c_str(), "rb");
    if (!f) { std::fprintf(stderr, "criaturas: nao abriu %s\n", caminho.c_str()); return false; }
    saida.clear();
    char buf[512];
    while (std::fgets(buf, sizeof buf, f)) {
        size_t n = std::strlen(buf);
        while (n > 0 && (buf[n - 1] == '\n' || buf[n - 1] == '\r')) buf[--n] = 0;
        if (buf[0] == 0 || buf[0] == '#') continue;
        char nome[48] = {0}, comp[24] = {0};
        DefCriatura d;
        float vel = 0;
        int r = std::sscanf(buf, "%47[^,],%d,%d,%d,%d,%23[^,],%f,%d,%d",
                            nome, &d.hp, &d.atk, &d.def, &d.xp, comp, &vel, &d.w, &d.h);
        if (r != 9) { std::fprintf(stderr, "criaturas: linha invalida: %s\n", buf); continue; }
        d.nome = nome; d.comportamento = comp; d.vel = vel;
        saida.push_back(d);
    }
    std::fclose(f);
    return !saida.empty();
}

Rect Criatura::caixaFoice() const {
    const float fw = 22;
    return dir > 0 ? Rect{x + w, y + 6, fw, 20} : Rect{x - fw, y + 6, fw, 20};
}

void Criatura::atualizar(const DefCriatura& d, const Jogador& j, const Mapa& m) {
    if (!vivo) return;
    dec(hurtT); dec(ataqueT); dec(cdT);

    const bool andar = d.comportamento == "andar";

    if (!andar) {   // "parado": ataca com a foice quando o jogador chega perto
        float dx = (j.x + Jogador::LARG / 2) - (x + w / 2);
        float dy = (j.y + Jogador::ALT) - (y + h);
        if (ataqueT <= 0 && cdT <= 0 && std::fabs(dx) < 44 && std::fabs(dy) < 32) {
            dir = dx >= 0 ? 1 : -1;
            ataqueT = 0.4f;
            cdT = 1.2f;
        }
        vx = 0;
    } else if (hurtT > 0) {
        vx *= 0.9f;
    } else {
        // vira na borda de um poço
        if (noChao) {
            int txF = piso((x + (dir > 0 ? w + 1 : -1)) / TILE);
            int tyF = piso((y + h + 2) / TILE);
            if (!m.solido(txF, tyF) && !m.plataforma(txF, tyF)) dir = -dir;
        }
        vx = dir * d.vel;
    }

    // --- horizontal ---
    if (vx != 0) {
        float nx = x + vx * DT;
        float frente = vx > 0 ? nx + w : nx;
        int tx = piso(frente / TILE);
        int ty0 = piso((y + 1) / TILE), ty1 = piso((y + h - 1) / TILE);
        bool parede = false;
        for (int ty = ty0; ty <= ty1; ++ty) if (m.solido(tx, ty)) parede = true;
        if (parede) { if (andar && hurtT <= 0) dir = -dir; vx = 0; }
        else x = nx;
    }

    // --- vertical ---
    float yAnt = y;
    vy += 900.0f * DT;
    if (vy > 400.0f) vy = 400.0f;
    y += vy * DT;
    noChao = false;
    if (vy >= 0) {
        int ty = piso((y + h) / TILE);
        int tx0 = piso(x / TILE), tx1 = piso((x + w - 0.01f) / TILE);
        for (int tx = tx0; tx <= tx1; ++tx) {
            if (m.solido(tx, ty) || (m.plataforma(tx, ty) && yAnt + h <= ty * TILE + 0.5f)) {
                y = ty * TILE - h; vy = 0; noChao = true; break;
            }
        }
    }
}

}  // namespace ss
