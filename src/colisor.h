#pragma once



#ifndef COLISOR_H
#define COLISOR_H
#include"Estruturas/lista.h"

class geometrico;
class objeto;

//ponteiro para objetos que colidem->chamar a função de tratamento de colisao!
//objeto 1 chama tratar_colisao(objeto2), e obj2 chama tratar_colisao(obj1)
class objetos_colidindo {
	objeto* obj1=NULL;
	objeto* obj2=NULL;
public:
	objetos_colidindo() { obj1 = NULL; obj2 = NULL; };
	objetos_colidindo(objeto* obj1_, objeto* obj2_) : obj1(obj1_), obj2(obj2_) {}
	void chamar_tratamento();
	~objetos_colidindo(){}
};

class colisor {
	static bool colisao_ponto_retangulo(geometrico * g1, geometrico * g2);
	static bool colisao_retangulo_retangulo(geometrico* g1, geometrico* g2);

public:

	static bool verificar_colisao(geometrico* g1, geometrico* g2);
	/*
	* Retorna uma lista com ponteiros aos objetos que colidem, ou lista vazia caso zero colisoes!
	*/
	static void verificar_multiplas_colisoes(lista<objeto*> &objs, lista<objetos_colidindo>& to_ret);
};





#endif // !COLISOR_H
