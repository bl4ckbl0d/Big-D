#pragma once
#ifndef TEXTURA_H
#define TEXTURA_H
#include <SDL3/SDL.h>

class textura {
private:
	SDL_Texture* text;
	float escala;
	SDL_FRect parte_desenho;//qual parte da textura sera desenhada
public:
	void set_texture(SDL_Texture* tex) { text = tex; }
	void set_escala(float es) { escala = es; }
	void set_parte_desenho(SDL_FRect p_desenho) { parte_desenho = p_desenho; }
	SDL_Texture* get_texture() { return text; }
	float get_escala() { return escala; }
	SDL_FRect get_parte_desenho() { return parte_desenho; }

	void liberar_textura();
	textura();

};








#endif