#include"cena.h"



void cena::set_background(objeto* bckg) {
	if (background != NULL) {
		delete background;
	}
	background = bckg;
}

void cena::adicionar_objeto(objeto* obj, obj_colide tipo) {
	if (tipo == obj_colide::COLIDIVEL) {
		objetos_dinamicos.adicionar(obj);
	}
	else {
		objetos_estaticos.adicionar(obj);
	}
}

void cena::remover_objeto(node<objeto*> *alvo) {
	objetos_dinamicos.remover(alvo);
}

void cena::set_estado_jogo(estado_jogo* estado) {
	this->estado = estado;
}

void cena::atualizar_objs() {
	for (lista<objeto*>::iterator it = objetos_estaticos.begin(); it != objetos_estaticos.end(); ++it) {
		(**it)->atualizar();
	}
	for (lista<objeto*>::iterator it = objetos_dinamicos.begin(); it != objetos_dinamicos.end(); ++it) {
		(**it)->atualizar();
	}
}

void cena::tratar_eventos(SDL_Event* evt) {
	for (lista<objeto*>::iterator it = objetos_estaticos.begin(); it != objetos_estaticos.end(); ++it) {
		(**it)->tratar_evento(evt);
	}
	for (lista<objeto*>::iterator it = objetos_dinamicos.begin(); it != objetos_dinamicos.end(); ++it) {
		(**it)->tratar_evento(evt);
	}
}

void cena::verificar_colisao() {
	colisor::verificar_multiplas_colisoes(objetos_dinamicos, objetos_coli);

	for (lista<objetos_colidindo>::iterator it = objetos_coli.begin(); it != objetos_coli.end(); ++it) {
		(**it).chamar_tratamento();
	}
	objetos_coli.limpar();
}