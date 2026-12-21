//
// Created by Gustyking on 20/12/2026.
//

#include "objeto.h"


objeto::objeto(ponto* pos, uint32_t profundidade,obj_tipo tipo) : posicao(*pos), profundidade(profundidade)
{
    textura = NULL;
    escala = 1;
    hitbox = NULL;
    this->tipo = tipo;
}

objeto::~objeto() {
    delete hitbox;
}



void objeto::atualizar(){

}