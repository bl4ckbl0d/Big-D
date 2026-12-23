//
// Created by Gustyking on 20/12/2026.
//

#include "renderizador.h"
#include <iostream>
#include <functional>

SDL_Renderer* renderizador::render = nullptr;
bool renderizador::render_hitbox = true;


void renderizador::renderizador_init(SDL_Window* janela, const char* APIgrafica) {
	render = SDL_CreateRenderer(janela, APIgrafica);
	render_hitbox = false;
}



SDL_Texture* renderizador::criar_textura(const char* nome_arquivo) {
	SDL_Texture* texture = NULL;
	if (render != NULL)
	{
		SDL_Surface* surface = SDL_LoadPNG(nome_arquivo);
		if (surface == NULL) {
			std::cout << "\nFalha em criar surface de: " << nome_arquivo;
			std::cout << "\nErro: " << SDL_GetError();
		}
		texture = SDL_CreateTextureFromSurface(render, surface);
		if (texture == NULL) {
			std::cout << "\nFalha em criar textura de:" << nome_arquivo;
			std::cout << "\nErro:" << SDL_GetError();
		}
		SDL_DestroySurface(surface);
	}
	else {
		std::cout << "\nFalha em criar textura, renderizador nao iniciado";
	}
	return texture;
}

void renderizador::renderizar(lista<objeto*> & objs) {
	//se a lista ja tiver ordenada ele nem passa dnv
	bool trocou = true;
	while (trocou) {
		trocou = false;
		for (lista<objeto*>::iterator it = objs.begin(); it != objs.end(); ++it) {
			lista<objeto*>::iterator prox = it.get_prox(it);
			if (prox != objs.end() && (**it)->get_profundidade() > (**prox)->get_profundidade()) {
				objeto* aux = **it;
				**it = **prox;
				**prox = aux;
				trocou = true;
			}
		}
	}
	for (lista<objeto*>::iterator it = objs.begin(); it != objs.end(); ++it) {
		render_obj(**it);
	}

}

void renderizador::render_obj(objeto* obj) {
	if (obj->get_texture() != NULL&&obj->get_text_bool())
	{
		SDL_FRect src = { 0.0f, 0.0f, static_cast<float>(obj->get_texture()->h), static_cast<float>(obj->get_texture()->w) };       // regi�o da textura (ou NULL p/ toda)
		SDL_FRect dest = { static_cast<float>(obj->get_ponto().get_x()), static_cast<float>(obj->get_ponto().get_y()), static_cast<float>(obj->get_texture()->h), static_cast<float>(obj->get_texture()->w) };       // posi��o na tela

		if (!SDL_RenderTexture(render, obj->get_texture(), &src, &dest)) {
			std::cout << "\n Falha em renderizar textura do objeto: " << obj->get_identificador();
			std::cout << "\n ERRO: " << SDL_GetError();
			std::cout << "\n Removendo textura..";
			obj->remover_textura();
		}
	}
	else {
		if (obj->get_text_bool()) {
			std::cout << "\nFalha em renderizar textura do objeto: " << obj->get_identificador();
			std::cout << "\nTextura era NULL... Destruindo textura";
			obj->remover_textura();
		}
	}
	if (render_hitbox) {
		geometrico* hitbox = obj->get_hitbox();

		if (hitbox != NULL) {
			switch (obj->get_hitbox()->get_tipo()) {
			case GEO_RETANGULO: {
				render_retangulo((retangulo*)obj->get_hitbox());
				break;
			}
			case GEO_PONTO: {
				render_ponto((ponto*)obj);
				break;
			}

			}
		}

	}
}


void renderizador::render_retangulo(retangulo* ret) {
	ponto p = ret->get_p1();
	int32_t altura = ret->get_altura();
	int32_t largura = ret->get_largura();
	SDL_FRect box = { (float)p.get_x(), (float)p.get_y(), static_cast<float>(largura), static_cast<float>(altura) };

	SDL_SetRenderDrawColor(render, 255, 0, 0, 128);  
	SDL_RenderRect(render, &box);  
}

void renderizador::render_ponto(ponto* p) {
	SDL_SetRenderDrawColor(render, 255, 255, 0, 255); // amarelo
	SDL_RenderPoint(render, p->get_x(), p->get_y());
}