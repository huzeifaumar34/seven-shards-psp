#pragma once
#include <cstdint>

namespace ss {

constexpr int   TILE   = 16;
constexpr int   TELA_L = 480;
constexpr int   TELA_A = 272;
constexpr float DT     = 1.0f / 60.0f;   // passo de tempo fixo

struct Rect { float x, y, w, h; };

inline bool intersecta(const Rect& a, const Rect& b) {
    return a.x < b.x + b.w && a.x + a.w > b.x && a.y < b.y + b.h && a.y + a.h > b.y;
}

template <class T> inline T limitar(T v, T a, T b) { return v < a ? a : (v > b ? b : v); }

// Gerador pseudoaleatório simples (xorshift32), sem alocação.
struct Rng {
    uint32_t s = 2463534242u;
    uint32_t prox() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
    float f() { return (prox() & 0xFFFFFF) / 16777216.0f; }   // [0,1)
};

}  // namespace ss
