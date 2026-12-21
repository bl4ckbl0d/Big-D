//
// Created by Gustyking on 20/12/2026.
//

#ifndef BIG_D_RENDERIZADOR_H
#define BIG_D_RENDERIZADOR_H
#include <SDL3/SDL.h>
#include"objeto.h"
#include"Estruturas/lista.h"

class renderizador {
private:
SDL_Renderer* render;
bool render_hitbox;

void render_retangulo(retangulo* ret);
void render_ponto(ponto* p);

public:
	//inicializa objeto, APIgrafica-> nome da API utilizada, directx.. vulkan.. etc
	renderizador(SDL_Window* janela, const char* APIgrafica);
	SDL_Renderer* get_render() { return render; }
	//cria textura com caminho de arquivo
	SDL_Texture* criar_textura(const char* nome_arquivo);
	void renderizar(lista<objeto> objs);
	void render_obj(objeto* obj);
		//seta renderização opicional de hitboxes dos objetos
inline	void set_render_hitbox(bool set) { render_hitbox = set; }
};


#endif //BIG_D_RENDERIZADOR_H