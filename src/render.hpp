#pragma once
#include <SDL.h>
#include "jogo.hpp"

namespace ss {
// Desenho com formas coloridas (placeholders). Texto entra no M1, com fonte acentuada.
void desenhar(SDL_Renderer* r, const Jogo& jogo);
}
