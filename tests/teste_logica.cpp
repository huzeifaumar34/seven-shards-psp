// Testes sem SDL: física, combate, XP, checkpoint e validação do mapa 1-1.
// Rodar da raiz do repositório:  ./build-teste/teste_logica
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>
#include "../src/jogo.hpp"

using namespace ss;

static int falhas = 0;
#define CHECK(cond) do { if (!(cond)) { std::printf("FALHOU %s:%d  %s\n", __FILE__, __LINE__, #cond); ++falhas; } } while (0)

static const char* TMP = "/tmp/ss_teste.map";

static void escreverMapaTeste() {
    // 60x17: chão na linha 14, plataforma fina (10..12,11), bloco de moeda (20,10), rato em 25
    FILE* f = std::fopen(TMP, "wb");
    std::fputs("nome=teste\ntamanho=60x17\ninicio=3,13\nfogueira=40,13\n---\n", f);
    for (int y = 0; y < 17; ++y) {
        std::string l(60, '.');
        if (y >= 14) l = std::string(60, '#');
        if (y == 11) for (int x = 10; x <= 12; ++x) l[x] = '=';
        if (y == 10) l[20] = 'B';
        std::fputs((l + "\n").c_str(), f);
    }
    std::fputs("---\nC rato_peste 25 13\nI moeda 30 13\n", f);
    std::fclose(f);
}

static void passos(Jogador& p, const Mapa& m, int n, Entrada e = Entrada()) {
    std::vector<Ponto> b;
    for (int i = 0; i < n; ++i) { p.atualizar(e, m, b); e.puloPress = false; e.ataquePress = false; }
}

static void testeFisica() {
    Mapa m; CHECK(m.carregar(TMP));
    Jogador p; p.colocar(3 * 16 + 8, 14 * 16);
    passos(p, m, 10);
    CHECK(p.noChao);
    CHECK(std::fabs(p.y + Jogador::ALT - 14 * 16) < 0.01f);

    // pulo completo (botão segurado): altura próxima de 60 px
    float base = p.y, minY = p.y;
    Entrada e; e.pulo = true; e.puloPress = true;
    std::vector<Ponto> b;
    for (int i = 0; i < 80; ++i) { p.atualizar(e, m, b); e.puloPress = false; if (p.y < minY) minY = p.y; }
    float altura = base - minY;
    std::printf("altura do pulo completo: %.1f px\n", altura);
    CHECK(altura > 55 && altura < 63);
    CHECK(p.noChao);

    // pulo curto (solta logo): bem mais baixo
    base = p.y; minY = p.y;
    e = Entrada(); e.pulo = true; e.puloPress = true;
    p.atualizar(e, m, b);
    e = Entrada();
    for (int i = 0; i < 60; ++i) { p.atualizar(e, m, b); if (p.y < minY) minY = p.y; }
    std::printf("altura do pulo curto: %.1f px\n", base - minY);
    CHECK(base - minY < 30);

    // coyote time: tira o chão e pula 3 quadros depois
    Mapa m2; m2.carregar(TMP);
    Jogador q; q.colocar(5 * 16 + 8, 14 * 16);
    passos(q, m2, 5);
    for (int x = 0; x < 20; ++x) for (int y = 14; y < 17; ++y) m2.definir(x, y, '.');
    passos(q, m2, 3);
    CHECK(!q.noChao);
    Entrada ej; ej.pulo = true; ej.puloPress = true;
    passos(q, m2, 1, ej);
    CHECK(q.vy < 0);

    // plataforma fina: sobe por baixo, pousa em cima, desce com Baixo+X
    Mapa m3; m3.carregar(TMP);
    Jogador r; r.colocar(11 * 16 + 8, 14 * 16);
    passos(r, m3, 5);
    Entrada ep; ep.pulo = true; ep.puloPress = true;
    for (int i = 0; i < 70; ++i) { r.atualizar(ep, m3, b); ep.puloPress = false; }
    CHECK(r.noChao);
    CHECK(std::fabs(r.y + Jogador::ALT - 11 * 16) < 0.01f);
    Entrada ed; ed.baixo = true; ed.puloPress = true;
    passos(r, m3, 1, ed);
    passos(r, m3, 60);
    CHECK(r.noChao);
    CHECK(std::fabs(r.y + Jogador::ALT - 14 * 16) < 0.01f);

    // parede lateral esquerda do mapa
    Jogador s; s.colocar(1 * 16 + 8, 14 * 16);
    Entrada el; el.esq = true;
    passos(s, m3, 120, el);
    CHECK(s.x >= 0);
}

static void testeAlcance() {
    // Maior distância horizontal de um pulo correndo (para conferir poços de até 4 tiles).
    Mapa m; m.carregar(TMP);
    Jogador p; p.colocar(2 * 16 + 8, 14 * 16);
    passos(p, m, 5);
    Entrada e; e.dir = true; e.pulo = true;
    std::vector<Ponto> b;
    for (int i = 0; i < 90; ++i) { e.puloPress = false; p.atualizar(e, m, b); }
    p.vx = 0;
    float x0 = p.x;
    e.puloPress = true;
    float nivelPes = p.y + Jogador::ALT;
    bool noAr = false;
    float xFim = x0;
    for (int i = 0; i < 120; ++i) {
        p.atualizar(e, m, b); e.puloPress = false;
        if (!p.noChao) noAr = true;
        xFim = p.x;
        if (noAr && p.noChao) break;
    }
    (void)nivelPes;
    std::printf("alcance do pulo correndo: %.1f px (%.1f tiles)\n", xFim - x0, (xFim - x0) / 16);
    CHECK(xFim - x0 > 4 * 16 + 8);   // poços de 4 tiles têm folga
}

static Entrada nada() { return Entrada(); }

static void testeJogo() {
    escreverMapaTeste();
    Jogo j;
    CHECK(j.iniciar("", TMP));
    CHECK(j.fase.criaturas.size() == 1 && j.fase.itens.size() == 1);

    // bloco de moeda: pula debaixo do B em (20,10)
    j.jogador.colocar(20 * 16 + 8, 14 * 16);
    for (int i = 0; i < 5; ++i) j.atualizar(nada());
    Entrada pe; pe.pulo = true; pe.puloPress = true;
    for (int i = 0; i < 40; ++i) { j.atualizar(pe); pe.puloPress = false; }
    CHECK(j.fase.mapa.tile(20, 10) == 'b');
    CHECK(j.fase.moedas == 1);

    // moeda no chão
    j.jogador.colocar(30 * 16 + 8, 14 * 16);
    j.atualizar(nada());
    CHECK(j.fase.moedas == 2);

    // combate: mata o rato, ganha 5 de XP
    j.jogador.colocar(23 * 16, 14 * 16);
    j.jogador.dir = 1;
    int xpAntes = j.atr.xp;
    for (int i = 0; i < 600 && j.fase.criaturas[0].vivo; ++i) {
        Entrada e; e.ataquePress = (i % 24 == 0);
        float dx = j.fase.criaturas[0].x - j.jogador.x;     // persegue o rato
        e.dir = dx > 18; e.esq = dx < -18;
        j.atualizar(e);
        if (j.estado != Jogo::Jogando) break;
    }
    CHECK(!j.fase.criaturas[0].vivo);
    CHECK(j.atr.xp == xpAntes + 5);

    // XP e nível (design 6.3): 6480 XP totais levam ao nível 25
    Atributos a; a.recalcular(0);
    a.ganharXp(40, 0);
    CHECK(a.nivel == 2 && a.xp == 0 && a.hpMax == 100);
    Atributos b2; b2.recalcular(0);
    b2.ganharXp(6480, 0);
    CHECK(b2.nivel == 25 && b2.xp == 0);
    Atributos c; c.recalcular(0); c.ganharXp(6479, 0);
    CHECK(c.nivel == 24);

    // dano (fórmulas percentuais)
    CHECK(danoRecebido(12, 7) == 11);
    CHECK(danoRecebido(90, 56) == 58);
}

static void testeCheckpoint() {
    Jogo j;
    CHECK(j.iniciar(""));          // fase 1-1 de verdade
    const Mapa& m = j.fase.mapa;
    CHECK(m.largura() == 200 && m.altura() == 17);

    // morrer sem fogueira volta ao início
    j.atr.hp = 0;
    j.atualizar(nada());
    CHECK(j.estado == Jogo::Morto);
    for (int i = 0; i < 50; ++i) j.atualizar(nada());
    Entrada ok; ok.confirmaPress = true;
    j.atualizar(ok);
    CHECK(j.estado == Jogo::Jogando);
    CHECK(std::fabs(j.jogador.x + Jogador::LARG / 2 - (m.inicioX * 16 + 8)) < 1.0f);

    // acende a fogueira, pega moedas depois, morre: moedas voltam ao valor do checkpoint
    j.fase.moedas = 3;
    j.jogador.colocar(m.fogueiraX * 16 + 8, (m.fogueiraY + 1) * 16);
    j.atualizar(nada());
    CHECK(j.fase.fogueiraAtiva);
    j.fase.moedas = 9;
    j.atr.hp = 0;
    j.atualizar(nada());
    for (int i = 0; i < 50; ++i) j.atualizar(nada());
    j.atualizar(ok);
    CHECK(j.estado == Jogo::Jogando);
    CHECK(j.fase.moedas == 3);
    CHECK(j.fase.fogueiraAtiva);
    CHECK(std::fabs(j.jogador.x + Jogador::LARG / 2 - (m.fogueiraX * 16 + 8)) < 1.0f);
}

static void testeMapa11() {
    Jogo j;
    CHECK(j.iniciar(""));
    const Mapa& m = j.fase.mapa;
    int fim = 0, coracoes = 0, ratos = 0, espantalhos = 0;
    for (const Item& it : j.fase.itens) {
        if (it.tipo == "fim") fim++;
        if (it.tipo == "coracao_negro") coracoes++;
        CHECK(it.x >= 0 && it.x < m.largura() && it.y >= 0 && it.y < m.altura());
        CHECK(!m.solido(it.x, it.y));
    }
    for (const Criatura& c : j.fase.criaturas) {
        int tx = (int)((c.x + c.w / 2) / 16);
        int ty = (int)((c.y + c.h - 1) / 16);
        CHECK(!m.solido(tx, ty));
        CHECK(m.solido(tx, ty + 1) || m.plataforma(tx, ty + 1));
        if (j.defs[c.def].nome == "rato_peste") ratos++; else espantalhos++;
    }
    CHECK(fim == 1 && coracoes == 1);
    CHECK(ratos >= 8 && espantalhos >= 2);
    CHECK(!m.solido(m.inicioX, m.inicioY) && m.solido(m.inicioX, m.inicioY + 1));
    CHECK(!m.solido(m.fogueiraX, m.fogueiraY) && m.solido(m.fogueiraX, m.fogueiraY + 1));
    std::printf("1-1: %d itens, %d criaturas (%d ratos, %d espantalhos)\n",
                (int)j.fase.itens.size(), (int)j.fase.criaturas.size(), ratos, espantalhos);
}

int main() {
    escreverMapaTeste();
    testeFisica();
    testeAlcance();
    testeJogo();
    testeCheckpoint();
    testeMapa11();
    if (falhas) { std::printf("\n%d falha(s)\n", falhas); return 1; }
    std::printf("\ntodos os testes passaram\n");
    return 0;
}
