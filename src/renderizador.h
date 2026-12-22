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
static SDL_Renderer* render;
static bool render_hitbox;

static void render_retangulo(retangulo* ret);
static void render_ponto(ponto* p);

public:
	//inicializa objeto, APIgrafica-> nome da API utilizada, directx.. vulkan.. etc
	static void renderizador_init(SDL_Window* janela, const char* APIgrafica);
	static SDL_Renderer* get_render() { return render; }
	//cria textura com caminho de arquivo
	static SDL_Texture* criar_textura(const char* nome_arquivo);
	static void renderizar(lista<objeto*>& objs);
	static void render_obj(objeto* obj);
		//seta renderização opicional de hitboxes dos objetos
static inline	void set_render_hitbox(bool set) { render_hitbox = set; }
};


#endif //BIG_D_RENDERIZADOR_H