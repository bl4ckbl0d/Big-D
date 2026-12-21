#include <SDL3/SDL.h>
#include <iostream>
#include "Estruturas/fila.h"
#include"renderizador.h"
using namespace std;

int main(int argc, char* argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Falha ao inicializar SDL: %s", SDL_GetError());
        return 1;
    }

    SDL_Window* janela = SDL_CreateWindow("Jogo", 800, 600, 0);
    
    renderizador rend(janela, NULL);

    

    bool rodando = true;
    while (rodando) {
        SDL_Event evento;
        while (SDL_PollEvent(&evento)) {
            if (evento.type == SDL_EVENT_QUIT ||
                (evento.type == SDL_EVENT_KEY_DOWN && evento.key.key == SDLK_ESCAPE)) {
                rodando = false;
            }
        }

        // --- draw aqui ---
        SDL_SetRenderDrawColor(rend.get_render(), 30, 30, 30, 255);
        SDL_RenderClear(rend.get_render());

        // ex: SDL_RenderTexture(renderer, textura, &src, &dest);
        // ex: desenhar_bbox(renderer, x, y, w, h);

        SDL_RenderPresent(rend.get_render());
    }

    SDL_DestroyRenderer(rend.get_render());
    SDL_DestroyWindow(janela);
    SDL_Quit();
    return 0;
}