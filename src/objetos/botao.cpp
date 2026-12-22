#include"botao.h"


botao::botao(ponto pos, uint32_t profundidade, obj_tipo tipo,fptr_on_click on_click, void* params)
    : objeto(pos, profundidade, tipo),on_click(on_click), params(params)
{
    colidindo = false;
}


void botao::atualizar() {
    colidindo = false;
}

void botao::tratar_colisao(objeto* obj) {


    switch (obj->get_tipo()){
    case OBJ_CURSOR:
        colidindo = true;
        break;
    default:
        break;
    }
}


void botao::tratar_evento(SDL_Event* evt) {
    if (evt->type == SDL_EVENT_MOUSE_BUTTON_DOWN && evt->button.button == SDL_BUTTON_LEFT&&colidindo) {
        if (on_click != NULL)
        {
            on_click(params);
        }
    }
}

/*Funcoes especificas de botao:
*/

void criar_vitor(void* params) {
    if (params != NULL)
    {
        lista<objeto*>* list = (lista<objeto*>*)params;
        botao * vitor= new botao(ponto(50, 50), 0, OBJETO_BTN, NULL, NULL);
        vitor->set_hitbox(new retangulo(ponto(50,50),10,10));
        vitor->set_texture(renderizador::criar_textura("imagens/vitor.pgn"));
        list->adicionar(vitor);
    }
}