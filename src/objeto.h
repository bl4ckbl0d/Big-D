//
// Created by Gustyking on 20/12/2026.
//

#ifndef BIG_D_OBJETO_H
#define BIG_D_OBJETO_H
#include<inttypes.h>
#include <SDL3/SDL.h>
#include"animacao.h"
#include"geometricos.h"
#include<string>
#include<iostream>
#include "textura.h"
/*Resumo: Classe base objeto, contem a base de todo objeto do jogo e define fun��es essenciais a todos
* 
* 
* 
*/
enum obj_tipo{OBJ_CURSOR,OBJETO_BTN,OBJ_NULO};

enum obj_colide{COLIDIVEL,NAO_COLIDIVEL};

class objeto {
	std::string identificador;
	obj_tipo tipo;
	ponto posicao;
	int32_t  profundidade;
	geometrico * hitbox;
	/*float escala;
	SDL_Texture* textura;*/
	textura text;
	bool tem_textura;
public:
	int32_t get_profundidade(){return profundidade;}
	void set_texture(SDL_Texture* tex) { text.set_texture(tex); tem_textura = true; }
	void set_hitbox(geometrico* hitbox) { this->hitbox = hitbox; }
	SDL_Texture* get_texture() { return text.get_texture(); }
	geometrico* get_hitbox() { return hitbox; }
	ponto get_ponto() { return posicao;}
	std::string get_identificador() { return identificador;}
	bool get_text_bool() { return tem_textura; }
	void set_identificador(std::string ident) { identificador = ident; }
	void set_escala(float escala) { text.set_escala(escala); }
	float get_escala() { return text.get_escala(); }
	obj_tipo get_tipo() { return tipo; }

	void remover_textura();
	void translocar(int32_t x, int32_t y);
	void mover_para(ponto p);


	objeto(ponto pos,uint32_t profundidade, obj_tipo tipo);
	~objeto();
	virtual void atualizar()=0;
	virtual void tratar_evento(SDL_Event* evento) = 0;
	virtual void tratar_colisao(objeto* obj) = 0;
};





#endif //BIG_D_OBJETO_H