//
// Created by Gustyking on 20/12/2026.
//

#include "objeto.h"


objeto::objeto(ponto  pos, uint32_t profundidade,obj_tipo tipo) : posicao(pos), profundidade(profundidade)
{
    textura = NULL;
    escala = 1;
    hitbox = NULL;
    this->tipo = tipo;
    tem_textura = false;
}

objeto::~objeto() {
    delete hitbox;
    SDL_DestroyTexture(textura);
}



//void objeto::atualizar(){
//
//}

void objeto::mover_para(ponto p) {
    posicao = p;
    if (hitbox) {
        hitbox->mover_para(p);
    }
}

void objeto::translocar(int32_t x, int32_t y) {
    posicao.translocar(x, y);
    if (hitbox) {
        hitbox->translocar(x, y);
    }
}

void objeto::remover_textura() {
    if (textura!=NULL) {
        SDL_DestroyTexture(textura);
        textura = NULL;
    }
    tem_textura = false;
}