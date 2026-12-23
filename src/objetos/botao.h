#pragma once

#ifndef BOTAO_H
#define BOTAO_H
#include"../objeto.h"
#include"../Estruturas/lista.h"
#include"../renderizador.h"
typedef void(*fptr_on_click)(void *params);

/*CALSSE BOTAO
* objeto que ao ser colidido e clicado chama a fun��o onclick, passando *params
* o ponteiro de parametro deve estar acessivel e nao deve ser deletado enquanto o botao
* estiver vivo
*/
class botao :public objeto {
	fptr_on_click on_click;
	void* params;
	bool colidindo;
public:
	
	botao(ponto pos, uint32_t profundidade, obj_tipo tipo,fptr_on_click on_click, void* params);
	void atualizar();
	void tratar_colisao(objeto* obj);
	void tratar_evento(SDL_Event *evento);
};

/*Funcoes especificas de botao:
*/

/*params = ponteiro a uma lista de objetos valida*/
void criar_vitor(void* params);






#endif