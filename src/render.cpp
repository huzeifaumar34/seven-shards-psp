#include "render.hpp"
#include <cmath>

namespace ss {

namespace {

SDL_Renderer* R = nullptr;

void cor(int r, int g, int b, int a = 255) { SDL_SetRenderDrawColor(R, (Uint8)r, (Uint8)g, (Uint8)b, (Uint8)a); }

void ret(float x, float y, float w, float h) {
    SDL_Rect rc = {(int)std::floor(x), (int)std::floor(y), (int)w, (int)h};
    SDL_RenderFillRect(R, &rc);
}

// Dígitos 3x5 (nível, moedas...), sem depender de fonte.
const char* DIG[10][5] = {
    {"###", "#.#", "#.#", "#.#", "###"}, {".#.", "##.", ".#.", ".#.", "###"},
    {"###", "..#", "###", "#..", "###"}, {"###", "..#", "###", "..#", "###"},
    {"#.#", "#.#", "###", "..#", "..#"}, {"###", "#..", "###", "..#", "###"},
    {"###", "#..", "###", "#.#", "###"}, {"###", "..#", "..#", "..#", "..#"},
    {"###", "#.#", "###", "#.#", "###"}, {"###", "#.#", "###", "..#", "###"}};

int numero(int x, int y, int v, int esc) {
    char buf[12];
    int n = 0;
    if (v == 0) buf[n++] = 0;
    else { int t = v; char tmp[12]; int k = 0; while (t > 0) { tmp[k++] = (char)(t % 10); t /= 10; } while (k) buf[n++] = tmp[--k]; }
    for (int i = 0; i < n; ++i) {
        for (int ly = 0; ly < 5; ++ly)
            for (int lx = 0; lx < 3; ++lx)
                if (DIG[(int)buf[i]][ly][lx] == '#') ret((float)(x + (i * 4 + lx) * esc), (float)(y + ly * esc), (float)esc, (float)esc);
    }
    return n * 4 * esc;
}

void fundo(float camX) {
    for (int i = 0; i < 8; ++i) {                       // céu em faixas
        cor(26 + i * 6, 12 + i * 3, 16 + i * 2);
        ret(0, (float)(i * 34), (float)TELA_L, 35);
    }
    for (int camada = 0; camada < 2; ++camada) {        // paralaxe: silhuetas de casas queimadas
        float fator = camada == 0 ? 0.25f : 0.5f;
        if (camada == 0) cor(36, 22, 26); else cor(24, 14, 18);
        int passo = camada == 0 ? 70 : 52;
        int base = (int)(camX * fator);
        int ini = base / passo - 1;
        for (int i = ini; i < ini + TELA_L / passo + 3; ++i) {
            unsigned h = (unsigned)(i * 2654435761u + camada * 97u) >> 8;
            int larg = 26 + (int)(h % 24), alt = 36 + (int)((h >> 5) % 56);
            float x = (float)(i * passo - base);
            ret(x, 218.0f - alt + (camada ? 0 : -8), (float)larg, (float)alt + 20);
            ret(x + larg / 3.0f, 218.0f - alt - 10 + (camada ? 0 : -8), 5, 12);   // viga quebrada
        }
    }
}

void tile(char c, int px, int py, bool acimaVazio) {
    switch (c) {
    case '#':
        cor(58, 42, 36);  ret((float)px, (float)py, 16, 16);
        cor(44, 31, 28);  ret((float)px, (float)py + 8, 16, 1);
        if (acimaVazio) { cor(96, 90, 84); ret((float)px, (float)py, 16, 3); }
        break;
    case 'B': cor(150, 108, 34); ret((float)px, (float)py, 16, 16); cor(214, 170, 60); ret((float)px + 4, (float)py + 4, 8, 8); break;
    case 'b': cor(70, 56, 40);   ret((float)px, (float)py, 16, 16); break;
    case 'X': cor(100, 100, 108); ret((float)px, (float)py, 16, 16); cor(60, 60, 66); ret((float)px + 3, (float)py, 2, 16); break;
    case '=': cor(120, 84, 52); ret((float)px, (float)py, 16, 4); cor(80, 56, 36); ret((float)px, (float)py + 4, 16, 1); break;
    case '^':
        cor(170, 170, 178);
        for (int k = 0; k < 4; ++k)
            for (int l = 0; l < 8; ++l) ret((float)(px + k * 4 + (l < 6 ? 1 : 0)), (float)(py + 16 - l - 1), (float)(l < 6 ? 2 : 4), 1);
        break;
    case '~': cor(30, 60, 100, 160); ret((float)px, (float)py, 16, 16); break;
    default: break;
    }
}

void mapa(const Jogo& j) {
    const Mapa& m = j.fase.mapa;
    int tx0 = (int)(j.camX / TILE), tx1 = tx0 + TELA_L / TILE + 1;
    for (int ty = 0; ty < m.altura(); ++ty)
        for (int tx = tx0; tx <= tx1; ++tx) {
            if (tx < 0 || tx >= m.largura()) continue;
            char c = m.tile(tx, ty);
            if (c == '.') continue;
            bool acima = ty == 0 || !m.solido(tx, ty - 1);
            tile(c, tx * TILE - (int)j.camX, ty * TILE, acima);
        }
}

void itens(const Jogo& j) {
    float t = (float)j.quadro;
    for (const Item& it : j.fase.itens) {
        if (!it.ativo) continue;
        float px = it.x * 16.0f - j.camX, py = it.y * 16.0f;
        if (it.tipo == "moeda")              { cor(240, 200, 60);  ret(px + 4, py + 4 + (float)std::sin(t * 0.1f + it.x) * 1.5f, 8, 8); cor(255, 240, 150); ret(px + 6, py + 6, 2, 4); }
        else if (it.tipo == "carne_seca")    { cor(150, 60, 50);   ret(px + 2, py + 5, 12, 7); cor(220, 200, 180); ret(px + 12, py + 4, 3, 3); }
        else if (it.tipo == "coracao_negro") { cor(60, 20, 80);    ret(px + 2, py + 3, 12, 9); ret(px + 5, py + 11, 6, 3); cor(140, 60, 170); ret(px + 4, py + 5, 3, 2); }
        else if (it.tipo == "lua_sangue")    { cor(190, 20, 30);   ret(px + 2, py + 2, 12, 12); cor(90, 8, 14); ret(px + 7, py + 2, 7, 12); }
        else if (it.tipo == "fim")           { cor(200, 200, 200); ret(px + 2, py - 16, 2, 32); cor(190, 40, 40); ret(px + 4, py - 16, 12, 8); }
    }
}

void fogueira(const Jogo& j) {
    const Mapa& m = j.fase.mapa;
    if (m.fogueiraX < 0) return;
    float px = m.fogueiraX * 16.0f - j.camX, py = m.fogueiraY * 16.0f;
    cor(70, 50, 40); ret(px + 2, py + 12, 12, 4);
    if (j.fase.fogueiraAtiva) {
        float f = 2.0f * (float)std::sin(j.quadro * 0.3f);
        cor(255, 120, 20); ret(px + 4, py + 4 - f, 8, 9 + f);
        cor(255, 210, 80); ret(px + 6, py + 7, 4, 6);
    } else {
        cor(90, 40, 30); ret(px + 5, py + 10, 6, 3);
    }
}

void criaturas(const Jogo& j) {
    for (const Criatura& c : j.fase.criaturas) {
        if (!c.vivo) continue;
        float px = c.x - j.camX, py = c.y;
        bool flash = c.hurtT > 0 && ((j.quadro / 3) & 1);
        const std::string& nome = j.defs[c.def].nome;
        if (nome == "rato_peste") {
            if (flash) cor(255, 255, 255); else cor(96, 84, 70);
            ret(px, py + 2, c.w, c.h - 2);
            cor(180, 60, 60); ret(px + (c.dir > 0 ? c.w - 3 : 1), py + 3, 2, 2);
        } else {
            if (flash) cor(255, 255, 255); else cor(160, 130, 60);
            ret(px + 5, py, 4, c.h);
            ret(px - 2, py + 8, c.w + 4, 4);
            cor(70, 50, 30); ret(px + 3, py - 2, 8, 8);
            if (c.temFoice()) { Rect f = c.caixaFoice(); cor(200, 200, 210); ret(f.x - j.camX, f.y, f.w, 4); }
        }
    }
}

void heroi(const Jogo& j) {
    const Jogador& p = j.jogador;
    if (p.invul > 0 && ((j.quadro / 4) & 1)) return;   // piscar
    float px = p.x - j.camX, py = p.y;
    cor(70, 90, 124);  ret(px - 2, py + 8, 16, 22);    // corpo (sprite 16x32 sobre hitbox 12x30)
    cor(214, 170, 140); ret(px, py, 12, 9);            // cabeça
    cor(30, 24, 24);   ret(px, py, 12, 3);
    cor(20, 20, 20);   ret(px + (p.dir > 0 ? 7.0f : 2.0f), py + 4, 2, 2);
    if (p.atacando()) {
        Rect a = p.caixaAtaque();
        cor(230, 230, 240, 200); ret(a.x - j.camX, a.y + 6, a.w, 4);
        cor(255, 255, 255, 90);  ret(a.x - j.camX, a.y, a.w, a.h);
    }
}

void hud(const Jogo& j) {
    const Atributos& a = j.atr;
    cor(20, 10, 12); ret(5, 5, 82, 8);
    cor(190, 30, 40); ret(6, 6, 80.0f * a.hp / (a.hpMax > 0 ? a.hpMax : 1), 6);
    cor(20, 10, 12); ret(5, 15, 62, 6);
    cor(50, 90, 200); ret(6, 16, 60.0f * a.mp / (a.mpMax > 0 ? a.mpMax : 1), 4);
    cor(20, 10, 12); ret(5, 23, 62, 3);
    cor(220, 190, 80);
    int need = xpProximo(a.nivel);
    ret(6, 24, a.nivel >= NIVEL_MAX ? 60.0f : 60.0f * a.xp / need, 1);
    cor(235, 235, 235); numero(92, 6, a.nivel, 2);                 // nível

    cor(240, 200, 60); ret(TELA_L - 70, 6, 6, 6);                 // moedas
    cor(235, 235, 235); numero(TELA_L - 60, 6, j.fase.moedas, 2);
    cor(190, 20, 30);  ret(TELA_L - 70, 18, 6, 6);                // luas de sangue
    cor(235, 235, 235); numero(TELA_L - 60, 18, j.fase.luas, 2);

    if (j.subiuT > 0)        { cor(255, 230, 120, 200); ret(TELA_L / 2.0f - 60, 40, 120, 4); }
    if (j.avisoFogueiraT > 0){ cor(255, 160, 60, 200);  ret(TELA_L / 2.0f - 40, 50, 80, 3); }
}

}  // namespace

void desenhar(SDL_Renderer* r, const Jogo& j) {
    R = r;
    SDL_SetRenderDrawBlendMode(R, SDL_BLENDMODE_BLEND);
    fundo(j.camX);
    mapa(j);
    itens(j);
    fogueira(j);
    criaturas(j);
    heroi(j);
    hud(j);

    if (j.estado == Jogo::Morto) {
        cor(90, 0, 0, 170); ret(0, 0, TELA_L, TELA_A);
        cor(20, 0, 0, 230); ret(TELA_L / 2.0f - 90, TELA_A / 2.0f - 12, 180, 24);
        cor(200, 20, 20);   ret(TELA_L / 2.0f - 80, TELA_A / 2.0f - 2, 160, 4);
    } else if (j.estado == Jogo::Concluida) {
        cor(0, 40, 10, 160); ret(0, 0, TELA_L, TELA_A);
        cor(20, 90, 40);     ret(TELA_L / 2.0f - 90, TELA_A / 2.0f - 12, 180, 24);
        cor(200, 255, 210);  ret(TELA_L / 2.0f - 80, TELA_A / 2.0f - 2, 160, 4);
    }
}

}  // namespace ss
