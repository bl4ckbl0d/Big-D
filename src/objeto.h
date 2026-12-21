//
// Created by Gustyking on 20/12/2026.
//

#ifndef BIG_D_OBJETO_H
#define BIG_D_OBJETO_H
#include<inttypes.h>
#include <SDL3/SDL.h>
#include"animacao.h"
#include"geometricos.h"
/*Resumo: Classe base objeto, contem a base de todo objeto do jogo e define funções essenciais a todos
* 
* 
* 
*/
enum obj_tipo{OBJ_NULO};

class objeto {
	obj_tipo tipo;
	ponto posicao;
	int32_t  profundidade;
	geometrico * hitbox;
	float escala;
	SDL_Texture* textura;
public:
	void set_texture(SDL_Texture* tex) { textura = tex; }
	void set_hitbox(geometrico* hitbox) { this->hitbox = hitbox; }
	SDL_Texture* get_texture() { return textura; }
	geometrico* get_hitbox() { return hitbox; }
	ponto get_ponto() { return posicao;}



	objeto(ponto *pos,uint32_t profundidade, obj_tipo tipo);
	~objeto();
	virtual void atualizar();
};


#endif //BIG_D_OBJETO_H