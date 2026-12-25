#include <SDL3/SDL.h>
#include <iostream>
#include "Estruturas/fila.h"
#include"renderizador.h"
#include"objetos/botao.h"
#include"objetos/cursor.h"
#include"colisor.h"
using namespace std;

int main(int argc, char* argv[]) {
    int janela_w = 1220;
    int janela_h = 780;

    if (!SDL_Init(SDL_INIT_VIDEO| SDL_INIT_AUDIO)) {
        SDL_Log("Falha ao inicializar SDL: %s", SDL_GetError());
        return 1;
    }

    SDL_Window* janela = SDL_CreateWindow("Jogo", janela_w, janela_h, SDL_WINDOW_RESIZABLE);
    
    renderizador::renderizador_init(janela, NULL);
    renderizador::set_render_hitbox(true);

    lista<objeto*> lst=lista<objeto*>();
    cursor* cu= new cursor(ponto(0, 0), 0, OBJ_CURSOR);
    cu->set_hitbox(new retangulo(ponto(0, 0), 10, 10));
    cu->mover_para(ponto(0, 0));
    lst.adicionar(cu);


    botao * btn= new botao(ponto(0, 0), 0, OBJETO_BTN, criar_vitor,(void*) & lst);
    btn->set_hitbox(new retangulo(ponto(0, 0), janela_w, janela_h));
    lst.adicionar(btn);
    lista<objetos_colidindo> lista_coli=lista<objetos_colidindo>();
   
    bool rodando = true;
    while (rodando) {
        btn->set_hitbox(new retangulo(ponto(0, 0), janela_w, janela_h));
        SDL_GetWindowSize(janela, &janela_w, &janela_h);
        SDL_Event evento;
        while (SDL_PollEvent(&evento)) {

            if (evento.type == SDL_EVENT_QUIT ||
                (evento.type == SDL_EVENT_KEY_DOWN && evento.key.key == SDLK_ESCAPE)) {
                rodando = false;
            }

            for (lista<objeto*>::iterator it = lst.begin(); it != lst.end(); ++it) {
                    (**it)->tratar_evento(&evento);
            }
            if (evento.type == SDL_EVENT_MOUSE_BUTTON_DOWN && evento.button.button == SDL_BUTTON_LEFT) {
                colisor::verificar_multiplas_colisoes(lst, lista_coli);
                for (lista<objetos_colidindo>::iterator it = lista_coli.begin(); it != lista_coli.end(); ++it) {
                    it->chamar_tratamento();
                }
                lista_coli.limpar();

            }

        }



        // --- draw aqui ---
        SDL_SetRenderDrawColor(renderizador::get_render(), 50, 50, 50, 255);
        SDL_RenderClear(renderizador::get_render());
       
    
        //tenho q destruir a lista de colisao acho
      
  
        for (lista<objeto*>::iterator it = lst.begin(); it != lst.end(); ++it) {
            (**it)->atualizar();
        }
        //btn->mover_para(ponto(rand() % janela_w, rand() % janela_h));
        renderizador::renderizar(lst);
       
        SDL_RenderPresent(renderizador::get_render());
    }
    std::cout << "\nTamanho da lista: " << lst.get_tamanho();
    SDL_DestroyRenderer(renderizador::get_render());
    SDL_DestroyWindow(janela);
    SDL_Quit();
    return 0;
}