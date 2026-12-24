#include"controlador_cena.h"


cena* controlador_cena::cena_atual = NULL;
cena* controlador_cena::proxima_cena = NULL;

void controlador_cena::iniciar(cena * cena_inicial) {
	cena_atual = cena_inicial;
	proxima_cena = NULL;
}

void controlador_cena::trocar_cena(cena* nova_cena) {
	if (cena_atual==NULL) {
		cena_atual = nova_cena;
	}
	else {
		if (proxima_cena == NULL) {
			proxima_cena = nova_cena;
		}
		else {
			if (nova_cena!=NULL) {
				delete nova_cena;//se nao der pra colocar deleta essa bomba ai
			}
		}
	}
}

void controlador_cena::atualizar_cena() {
	if(cena_atual)
	cena_atual->atualizar_objs();
}

void controlador_cena::colisao_cena() {
	if(cena_atual)
	cena_atual->verificar_colisao();
}

void controlador_cena::tratar_cena(SDL_Event* evt) {
	if (cena_atual)
		cena_atual->tratar_eventos(evt);
}

void controlador_cena::atualizar_controlador() {
	if (proxima_cena != NULL) {
		//tem que trocar de cena :(
		delete cena_atual;
		cena_atual = proxima_cena;
		proxima_cena = NULL;
	}
}