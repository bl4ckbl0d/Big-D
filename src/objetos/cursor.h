#pragma once
#ifndef CURSOR_H
#define CURSOR_H
#include"../objeto.h"
#include"../Estruturas/lista.h"
#include"../renderizador.h"

class cursor :public objeto {
	
	
public:

	cursor(ponto pos, uint32_t profundidade, obj_tipo tipo);
	void atualizar();
	void tratar_colisao(objeto* obj);
	void tratar_evento(SDL_Event* evento);
};









#endif