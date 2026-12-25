


#include"cursor.h"
#include <iostream>

cursor::cursor(ponto pos, uint32_t profundidade, obj_tipo tipo) : objeto(pos, profundidade, tipo)
{
}


void cursor::atualizar() {

}

void cursor::tratar_colisao(objeto* obj) {
	if (obj->get_tipo() == OBJETO_BTN) {
		std::cout << "oiiiii eu funcionei"<<std::endl;
	}
	return;
}

void cursor::tratar_evento(SDL_Event * evt) {

	
	float x, y;
	SDL_GetMouseState(&x, &y);
	this->mover_para(ponto((int32_t)x, (int32_t)y));
}