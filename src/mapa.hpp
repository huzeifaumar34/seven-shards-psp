#pragma once
#include <string>
#include <vector>
#include "util.hpp"

namespace ss {

struct Spawn {
    char        tipo;   // 'C' criatura, 'I' item
    std::string nome;
    int         x, y;   // posição em tiles
};

// Fase em texto (ver docs, seção 11.6). Legenda:
//  . vazio   # sólido   = plataforma fina   ^ espinhos   ~ água
//  B bloco de moeda   b bloco usado   X bloco rachado (Guardião)
class Mapa {
public:
    bool carregar(const std::string& caminho);

    char tile(int tx, int ty) const;
    void definir(int tx, int ty, char c);
    bool solido(int tx, int ty) const;
    bool plataforma(int tx, int ty) const { return tile(tx, ty) == '='; }

    int largura() const { return largura_; }
    int altura()  const { return altura_; }

    std::string nome, tileset, musica;
    int fogueiraX = -1, fogueiraY = -1;
    int inicioX = 2, inicioY = 2;
    std::vector<Spawn> spawns;

private:
    int largura_ = 0, altura_ = 0;
    std::vector<char> tiles_;
};

}  // namespace ss
