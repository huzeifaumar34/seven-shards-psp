#pragma once
#include <vector>
#include "mapa.hpp"
#include "util.hpp"

namespace ss {

struct Entrada {
    bool esq = false, dir = false, cima = false, baixo = false;
    bool pulo = false;            // segurado
    bool puloPress = false;       // acabou de apertar
    bool ataquePress = false;
    bool confirmaPress = false;
};

struct Ponto { int x, y; };

// Valores iniciais do design (seção 5), a ajustar nos testes.
struct FisicaCfg {
    float velMax    = 120.0f;
    float acel      = 600.0f;
    float atrito    = 800.0f;
    float pulo      = 330.0f;
    float gravidade = 900.0f;
    float quedaMax  = 400.0f;
    float coyote    = 0.1f;
    float buffer    = 0.1f;
    float invul     = 1.0f;
};

class Jogador {
public:
    static constexpr float LARG = 12.0f, ALT = 30.0f;   // hitbox (sprite 16x32)

    float x = 0, y = 0, vx = 0, vy = 0;
    int   dir = 1;
    bool  noChao = false;
    float multVel = 1.0f;

    float coyote = 0, buffer = 0, invul = 0, ataqueT = 0, cooldown = 0, descerT = 0, knockT = 0;
    bool  cortouPulo = false;
    int   golpeId = 0;
    FisicaCfg cfg;

    // px = centro horizontal, py = base (pés)
    void colocar(float px, float py) { x = px - LARG / 2; y = py - ALT; vx = vy = 0; noChao = false; }

    Rect caixa() const { return {x, y, LARG, ALT}; }
    bool atacando() const { return ataqueT > 0; }
    Rect caixaAtaque() const;

    void atualizar(const Entrada& e, const Mapa& m, std::vector<Ponto>& batidas);
    void ferir(int dirEmpurrao);
    void quicar(float v) { vy = -v; noChao = false; cortouPulo = true; }

private:
    void resolverX(const Mapa& m);
    void resolverY(const Mapa& m, float yAnt, std::vector<Ponto>& batidas);
    bool sobrePlataformaFina(const Mapa& m) const;
};

}  // namespace ss
