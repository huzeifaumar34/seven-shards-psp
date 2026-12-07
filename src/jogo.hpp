#pragma once
#include <string>
#include <vector>
#include "combate.hpp"
#include "criatura.hpp"
#include "jogador.hpp"
#include "mapa.hpp"
#include "util.hpp"

namespace ss {

constexpr int NIVEL_MAX = 25;
constexpr int DANO_ESPINHO = 12;   // valor inicial (o design ainda não define)

inline int xpProximo(int nivel) { return 40 + 20 * (nivel - 1); }

// Herói (seção 6.2). Corações Negros somam +20 HP máximos cada.
struct Atributos {
    int nivel = 1, xp = 0;
    int hpMax = 90, hp = 90, mpMax = 30, mp = 30;
    int atk = 10, mag = 5, def = 7;

    void recalcular(int coracoes) {
        hpMax = 90 + 10 * (nivel - 1) + 20 * coracoes;
        mpMax = 30 + 3 * (nivel - 1);
        atk = 10 + 2 * (nivel - 1);
        mag = 5 + (nivel - 1);
        def = 7 + (nivel - 1);
        if (hp > hpMax) hp = hpMax;
        if (mp > mpMax) mp = mpMax;
    }
    // devolve true se subiu de nível
    bool ganharXp(int v, int coracoes) {
        bool subiu = false;
        xp += v;
        while (nivel < NIVEL_MAX && xp >= xpProximo(nivel)) {
            xp -= xpProximo(nivel);
            nivel++;
            recalcular(coracoes);
            hp = hpMax; mp = mpMax;
            subiu = true;
        }
        return subiu;
    }
};

struct Item {
    std::string tipo;   // moeda, carne_seca, coracao_negro, lua_sangue, fim
    int x = 0, y = 0;
    bool ativo = true;
    Rect caixa() const {
        if (tipo == "fim") return {x * 16.0f, (y - 1) * 16.0f, 16, 32};
        return {x * 16.0f + 2, y * 16.0f + 2, 12, 12};
    }
};

// Tudo que volta atrás quando o jogador morre (estado na última fogueira).
struct Fase {
    Mapa mapa;
    std::vector<Criatura> criaturas;
    std::vector<Item> itens;
    int  moedas = 0, coracoes = 0, luas = 0;
    bool fogueiraAtiva = false;
};

class Jogo {
public:
    enum Estado { Jogando, Morto, Concluida };

    bool iniciar(const std::string& base, const std::string& arquivoMapa = "assets/fases/1-1.map");
    void atualizar(const Entrada& e);

    Fase fase;
    Jogador jogador;
    Atributos atr;
    Estado estado = Jogando;
    std::vector<DefCriatura> defs;

    float camX = 0;
    float morteT = 0, avisoFogueiraT = 0, subiuT = 0;
    int   mortes = 0;
    int   quadro = 0;

private:
    void popular();
    void reviver();
    void atualizarJogando(const Entrada& e);
    void ferirJogador(int atkInimigo, float origemX);
    void matar(Criatura& c);
    void coletar(Item& it);
    void atualizarCamera(bool forcar);

    Fase checkpoint_;
    float cpX_ = 0, cpY_ = 0;
    Rng rng_;
    std::string base_, arquivoMapa_;
};

}  // namespace ss
