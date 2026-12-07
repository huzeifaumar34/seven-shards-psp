#include <SDL.h>
#include <cstdio>
#include <cstring>
#include <string>
#include "jogo.hpp"
#include "render.hpp"

#ifdef SS_PSP
#include <psppower.h>
#endif

using namespace ss;

// Botões do porte SDL2 para PSP (índices de SDL_JoystickGetButton).
// Confirmar no M0/M1 no PPSSPP: se algum botão vier trocado, ajustar aqui.
namespace btn {
constexpr int TRIANGULO = 0, CIRCULO = 1, XIS = 2, QUADRADO = 3, L = 4, R = 5,
              BAIXO = 6, ESQUERDA = 7, CIMA = 8, DIREITA = 9, SELECT = 10, START = 11;
}

struct Teclado {
    bool esq = false, dir = false, cima = false, baixo = false, pulo = false, ataque = false, confirma = false;
};

static Teclado lerEntrada(SDL_Joystick* joy) {
    Teclado t;
    const Uint8* k = SDL_GetKeyboardState(nullptr);
    t.esq    = k[SDL_SCANCODE_LEFT];
    t.dir    = k[SDL_SCANCODE_RIGHT];
    t.cima   = k[SDL_SCANCODE_UP];
    t.baixo  = k[SDL_SCANCODE_DOWN];
    t.pulo   = k[SDL_SCANCODE_Z] || k[SDL_SCANCODE_SPACE];
    t.ataque = k[SDL_SCANCODE_X];
    t.confirma = k[SDL_SCANCODE_RETURN] || k[SDL_SCANCODE_Z];
    if (joy) {
        t.esq    |= SDL_JoystickGetButton(joy, btn::ESQUERDA) != 0;
        t.dir    |= SDL_JoystickGetButton(joy, btn::DIREITA) != 0;
        t.cima   |= SDL_JoystickGetButton(joy, btn::CIMA) != 0;
        t.baixo  |= SDL_JoystickGetButton(joy, btn::BAIXO) != 0;
        t.pulo   |= SDL_JoystickGetButton(joy, btn::XIS) != 0;
        t.ataque |= SDL_JoystickGetButton(joy, btn::QUADRADO) != 0;
        t.confirma |= SDL_JoystickGetButton(joy, btn::XIS) != 0 || SDL_JoystickGetButton(joy, btn::START) != 0;
        if (SDL_JoystickNumAxes(joy) >= 2) {
            int ax = SDL_JoystickGetAxis(joy, 0), ay = SDL_JoystickGetAxis(joy, 1);
            const int zona = 12000;
            t.esq |= ax < -zona; t.dir |= ax > zona; t.cima |= ay < -zona; t.baixo |= ay > zona;
        }
    }
    return t;
}

static std::string diretorioBase(int argc, char** argv) {
#ifdef SS_PSP
    // No PSP os assets ficam ao lado do EBOOT.PBP.
    if (argc > 0 && argv[0]) {
        std::string s = argv[0];
        size_t p = s.find_last_of("/\\");
        if (p != std::string::npos) return s.substr(0, p + 1);
    }
    return "";
#else
    // No PC: raiz do repositório (ou passe a pasta como primeiro argumento).
    if (argc > 1) { std::string s = argv[1]; if (!s.empty() && s.back() != '/') s += '/'; return s; }
    return "";
#endif
}

int main(int argc, char** argv) {
#ifdef SS_PSP
    scePowerSetClockFrequency(333, 333, 166);
#endif
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_JOYSTICK) != 0) {
        std::fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 1;
    }
#ifdef SS_PSP
    const int escalaJanela = 1;   // a tela do PSP é 480x272; janela maior mostra só o canto superior esquerdo
#else
    const int escalaJanela = 2;
#endif
    SDL_Window* janela = SDL_CreateWindow("Seven Shards", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                                          TELA_L * escalaJanela, TELA_A * escalaJanela, SDL_WINDOW_SHOWN);
    SDL_Renderer* rend = janela ? SDL_CreateRenderer(janela, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC) : nullptr;
    if (!rend) { std::fprintf(stderr, "janela/renderer: %s\n", SDL_GetError()); SDL_Quit(); return 1; }
    SDL_RenderSetLogicalSize(rend, TELA_L, TELA_A);

    SDL_Joystick* joy = SDL_NumJoysticks() > 0 ? SDL_JoystickOpen(0) : nullptr;

    Jogo jogo;
    if (!jogo.iniciar(diretorioBase(argc, argv))) {
        std::fprintf(stderr, "falha ao carregar a fase 1-1\n");
        SDL_Quit();
        return 1;
    }

    Teclado antes;
    bool rodando = true;
    Uint32 anterior = SDL_GetTicks();
    float acum = 0;

    while (rodando) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) rodando = false;
            if (ev.type == SDL_KEYDOWN && ev.key.keysym.sym == SDLK_ESCAPE) rodando = false;
        }

        Uint32 agora = SDL_GetTicks();
        acum += (agora - anterior) / 1000.0f;
        anterior = agora;
        if (acum > 0.25f) acum = 0.25f;   // evita espiral após travadas

        while (acum >= DT) {
            Teclado t = lerEntrada(joy);
            Entrada e;
            e.esq = t.esq; e.dir = t.dir; e.cima = t.cima; e.baixo = t.baixo;
            e.pulo = t.pulo;
            e.puloPress = t.pulo && !antes.pulo;
            e.ataquePress = t.ataque && !antes.ataque;
            e.confirmaPress = t.confirma && !antes.confirma;
            antes = t;
            jogo.atualizar(e);
            acum -= DT;
        }

        SDL_SetRenderDrawColor(rend, 0, 0, 0, 255);
        SDL_RenderClear(rend);
        desenhar(rend, jogo);
        SDL_RenderPresent(rend);
    }

    if (joy) SDL_JoystickClose(joy);
    SDL_DestroyRenderer(rend);
    SDL_DestroyWindow(janela);
    SDL_Quit();
    return 0;
}
