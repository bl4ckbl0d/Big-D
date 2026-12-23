
#include"textura.h"


void textura::liberar_textura() {
	if (text != NULL)
	{
		SDL_DestroyTexture(this->text);
		text = NULL;
	}
}


textura::textura() {
	this->escala = 1;
	this->parte_desenho = {};
	this->text = NULL;
}