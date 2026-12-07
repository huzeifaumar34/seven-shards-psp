#pragma once
#include "util.hpp"

namespace ss {

// Fórmulas da seção 6.6 do design (valores iniciais).
inline int danoCausado(float atributo, float mult, int defAlvo, Rng& r, bool* critico = nullptr) {
    float d = atributo * mult * 100.0f / (100.0f + (float)defAlvo);
    d *= 0.95f + 0.10f * r.f();
    bool c = r.f() < 0.05f;
    if (c) d *= 1.5f;
    if (critico) *critico = c;
    int v = (int)(d + 0.5f);
    return v < 1 ? 1 : v;
}

inline int danoRecebido(int atkInimigo, int defJogador) {
    int v = (int)((float)atkInimigo * 100.0f / (100.0f + (float)defJogador) + 0.5f);
    return v < 1 ? 1 : v;
}

}  // namespace ss
