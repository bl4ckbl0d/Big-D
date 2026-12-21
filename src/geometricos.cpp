#include"geometricos.h"
#include"colisor.h"




ponto::ponto(int32_t x, int32_t y) {
	set_tipo(GEO_PONTO);
	this->x = x;
	this->y = y;
}

void ponto::translocar(int32_t x, int32_t y) {
	this->x += x;
	this->y += y;
}

bool ponto::colisao(geometrico* obj) {
	return colisor::verificar_colisao(this, obj);
}

void ponto::mover_para(ponto* p) {
	*this = *p;
}


/**************************************************************************************************************************/




retangulo::retangulo(ponto p1, ponto p2) {
	set_tipo(GEO_RETANGULO);
	this->x1 = p1.get_x();
	this->x2 = p2.get_x();
	this->y1 = p1.get_y();
	this->y2 = p2.get_y();
}

retangulo::retangulo(ponto centro, int32_t lado_horizontal, int32_t lado_vertical) {
	set_tipo(GEO_RETANGULO);
	this->x1 = centro.get_x() - (lado_horizontal / 2);
	this->x2 = centro.get_x() + (lado_horizontal / 2);
	this->y1 = centro.get_y() - (lado_vertical / 2);
	this->y2 = centro.get_y() + (lado_vertical / 2);
}

bool retangulo::colisao(geometrico* obj) {
	return colisor::verificar_colisao(this, obj);
}

void retangulo::translocar(int32_t x, int32_t y) {
	x1 += x;
	x2 += x;
	y1 += y;
	y2 += y;
}

void retangulo::mover_para(ponto* p){
	uint32_t lado_horizontal = x2 - x1;
	uint32_t lado_vertical = y2 - y1;
	this->x1 = p->get_x() - (lado_horizontal / 2);
	this->x2 = p->get_x() + (lado_horizontal / 2);
	this->y1 = p->get_y() - (lado_vertical / 2);
	this->y2 = p->get_y() + (lado_vertical / 2);
}


/**************************************************************************************************************************/



