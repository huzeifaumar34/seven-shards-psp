#include "mapa.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace ss {

static void cortarFim(char* s) {
    size_t n = std::strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) s[--n] = 0;
}

bool Mapa::carregar(const std::string& caminho) {
    FILE* f = std::fopen(caminho.c_str(), "rb");
    if (!f) { std::fprintf(stderr, "mapa: nao abriu %s\n", caminho.c_str()); return false; }

    tiles_.clear();
    spawns.clear();
    largura_ = altura_ = 0;
    fogueiraX = fogueiraY = -1;

    std::vector<std::string> linhas;
    char buf[1024];
    int secao = 0;

    while (std::fgets(buf, sizeof buf, f)) {
        cortarFim(buf);
        if (std::strcmp(buf, "---") == 0) { secao++; continue; }

        if (secao == 0) {
            if (buf[0] == 0 || buf[0] == '#') continue;
            char* eq = std::strchr(buf, '=');
            if (!eq) continue;
            *eq = 0;
            const char* chave = buf;
            const char* valor = eq + 1;
            if      (!std::strcmp(chave, "nome"))    nome = valor;
            else if (!std::strcmp(chave, "tileset")) tileset = valor;
            else if (!std::strcmp(chave, "musica"))  musica = valor;
            else if (!std::strcmp(chave, "tamanho")) std::sscanf(valor, "%dx%d", &largura_, &altura_);
            else if (!std::strcmp(chave, "fogueira")) std::sscanf(valor, "%d,%d", &fogueiraX, &fogueiraY);
            else if (!std::strcmp(chave, "inicio"))   std::sscanf(valor, "%d,%d", &inicioX, &inicioY);
        } else if (secao == 1) {
            linhas.push_back(buf);
        } else if (buf[0] == 'C' || buf[0] == 'I') {
            char tipo = 0, nomeBuf[64] = {0};
            int x = 0, y = 0;
            if (std::sscanf(buf, "%c %63s %d %d", &tipo, nomeBuf, &x, &y) == 4)
                spawns.push_back({tipo, nomeBuf, x, y});
        }
    }
    std::fclose(f);

    if (largura_ <= 0 || altura_ <= 0 || (int)linhas.size() < altura_) {
        std::fprintf(stderr, "mapa: tamanho invalido (%dx%d, %d linhas)\n", largura_, altura_, (int)linhas.size());
        return false;
    }
    tiles_.assign((size_t)largura_ * altura_, '.');
    for (int y = 0; y < altura_; ++y)
        for (int x = 0; x < largura_ && x < (int)linhas[y].size(); ++x)
            tiles_[(size_t)y * largura_ + x] = linhas[y][x];
    return true;
}

char Mapa::tile(int tx, int ty) const {
    if (tx < 0 || tx >= largura_) return '#';   // paredes laterais
    if (ty < 0 || ty >= altura_) return '.';    // acima e abaixo: vazio (poço)
    return tiles_[(size_t)ty * largura_ + tx];
}

void Mapa::definir(int tx, int ty, char c) {
    if (tx < 0 || tx >= largura_ || ty < 0 || ty >= altura_) return;
    tiles_[(size_t)ty * largura_ + tx] = c;
}

bool Mapa::solido(int tx, int ty) const {
    char c = tile(tx, ty);
    return c == '#' || c == 'B' || c == 'b' || c == 'X';
}

}  // namespace ss
