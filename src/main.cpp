#include <SDL3/SDL.h>
#include <iostream>
#include "Estruturas/fila.h"
using namespace std;

int main(int argc, char* argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "Erro ao iniciar SDL: " << SDL_GetError() << '\n';
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Five Nights With Big D",
        1280,
        720,
        SDL_WINDOW_RESIZABLE
    );

    if (window == nullptr) {
        std::cerr << "Erro ao criar janela: " << SDL_GetError() << '\n';
        SDL_Quit();
        return 1;
    }






    bool rodando = true;
    SDL_Event event;

    while (rodando) {

        constexpr Uint64 ALVO_FPS = 60;
        constexpr Uint64 TEMPO_FRAME_NS = 1'000'000'000ULL / ALVO_FPS;

        Uint64 inicioFrame = SDL_GetTicksNS();

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                rodando = false;
            }
        }

        Uint64 duracaoFrame = SDL_GetTicksNS() - inicioFrame;
        std::cout<<1'000'000'000.0 / duracaoFrame<<std::endl;
        if (duracaoFrame < TEMPO_FRAME_NS) {
            SDL_DelayNS(TEMPO_FRAME_NS - duracaoFrame);
        }

    }

    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}