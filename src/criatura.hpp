#pragma once
#include <string>
#include <vector>
#include "jogador.hpp"
#include "mapa.hpp"

namespace ss {

// Definição vinda de assets/dados/criaturas.csv
struct DefCriatura {
    std::string nome;
    int   hp = 1, atk = 1, def = 0, xp = 0;
    std::string comportamento;   // "andar" | "parado"
    float vel = 0;
    int   w = 12, h = 12;
};

bool carregarDefs(const std::string& caminho, std::vector<DefCriatura>& saida);

struct Criatura {
    int   def = 0;                 // índice na tabela de definições
    float x = 0, y = 0, vx = 0, vy = 0;
    float w = 12, h = 12;
    int   dir = -1;
    int   hp = 1;
    bool  vivo = true;
    bool  noChao = false;
    float hurtT = 0, ataqueT = 0, cdT = 0;
    int   golpeVisto = -1;         // último golpe do jogador que já a atingiu

    Rect caixa() const { return {x, y, w, h}; }
    bool temFoice() const { return ataqueT > 0; }
    Rect caixaFoice() const;

    void atualizar(const DefCriatura& d, const Jogador& j, const Mapa& m);
};

}  // namespace ss
