#include <SDL3/SDL.h>
#include <iostream>
using namespace std;

int main(int argc, char* argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("SDL3 no CLion", 800, 600, 0);
    if (!window) {
        SDL_Quit();
        return 1;
    }

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }







        SDL_Delay(16);
    }
    
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}