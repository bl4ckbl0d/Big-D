//
// Created by Gustyking on 20/12/2026.
//

#include "renderizador.h"


renderizador::renderizador(SDL_Window* janela, const char* APIgrafica) {
	render = SDL_CreateRenderer(janela, APIgrafica);
	render_hitbox = false;
}



SDL_Texture* renderizador::criar_textura(const char* nome_arquivo) {
	SDL_Surface* surface = SDL_LoadPNG(nome_arquivo);
	SDL_Texture* texture = SDL_CreateTextureFromSurface(render,surface);
	SDL_DestroySurface(surface);
	return texture;
}

void renderizador::renderizar(lista<objeto> objs) {
	for (lista<objeto>::iterator it = objs.begin(); it != objs.end(); ++it) {
		render_obj(*it);
	}

}

void renderizador::render_obj(objeto* obj) {
	SDL_FRect src = { 0, 0, 64, 64 };       // região da textura (ou NULL p/ toda)
	SDL_FRect dest = { obj->get_ponto().get_x(), obj->get_ponto().get_y(), 64, 64};       // posição na tela

	SDL_RenderTexture(render, obj->get_texture(), &src, &dest);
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
	SDL_FRect box = { (float)p.get_x(), (float)p.get_y(),largura,altura};

	SDL_SetRenderDrawColor(render, 255, 0, 0, 128);  
	SDL_RenderRect(render, &box);  
}

void renderizador::render_ponto(ponto* p) {
	SDL_SetRenderDrawColor(render, 255, 255, 0, 255); // amarelo
	SDL_RenderPoint(render, p->get_x(), p->get_y());
}