#pragma once

/* Formas geometricas com identificador de tipo para testes de colisão, responsavel por as definir e tratar as colisoes!
*/


/*Todo objeto possui um identificador de tipo, para detecção de colisao a classe colisor é usada
* translocar-> anda em x,y
* mover_para-> move para ponto 
* colisao-> verifica colisao do objeto com outro passado como parametro
*/


#ifndef GEOMETRICOS_H
#define GEOMETRICOS_H
#include<inttypes.h>
class colisor;
enum geo_tipos: uint8_t{GEO_RETANGULO,GEO_PONTO};

/*Tipo base:
*/
class ponto;
class geometrico {
private:
	geo_tipos tipo;
public:
	inline void set_tipo(geo_tipos tipo) { this->tipo = tipo; };
	inline geo_tipos get_tipo() { return this->tipo; };

	virtual bool colisao(geometrico *forma) = 0;
	virtual void translocar(int32_t x,int32_t y) = 0;
	virtual void mover_para(ponto  p) = 0;
};


class ponto :public geometrico {
private:
	int32_t x, y;
public:
	ponto(int32_t x, int32_t y);
	inline int32_t get_x() { return x; };
	inline int32_t get_y() { return y; };

	bool colisao(geometrico* forma);
	void translocar(int32_t x, int32_t y);
	void mover_para(ponto p);
	
};




class retangulo:public geometrico {
private:
	int32_t x1, y1, x2, y2;
public:
	retangulo(ponto p1, ponto p2);
	retangulo(ponto centro, int32_t lado_horizontal, int32_t lado_vertical);
	inline ponto get_p2() { return ponto(x2, y2); }
	inline ponto get_p1() { return ponto(x1, y1); }
	inline int32_t get_altura() { return y2 - y1; }
	inline int32_t get_largura() { return x2 - x1; }

	bool colisao(geometrico* forma);
	void translocar(int32_t x, int32_t y);
	void mover_para(ponto  p);

};








#endif // !GEOMETRICOS_H

