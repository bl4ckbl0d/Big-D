#include "colisor.h"
#include "geometricos.h"
#include<iostream>
#include"objeto.h"

bool colisor::verificar_colisao(geometrico* g1, geometrico* g2) {

	if (!g1 || !g2) {
		std::cout << "\nFalha em verificar colisao, ptrs nulos!: g1: " << g1 << " g2" << g2 << "\n";
		return false;
}

#define CHAVE(a, b) ((uint16_t)(((a) << 8) | (b)))
uint16_t chave = CHAVE(g1->get_tipo(), g2->get_tipo());
switch (chave)
{
case CHAVE(GEO_PONTO, GEO_RETANGULO):
case CHAVE(GEO_RETANGULO, GEO_PONTO):
{
	return colisao_ponto_retangulo(g1, g2);
	break;
}
case CHAVE(GEO_RETANGULO,GEO_RETANGULO):
	return colisao_retangulo_retangulo(g1, g2);

default:
	std::cout << "\n tratamento de colisao inexistente tipos[" << g1->get_tipo() << "," << g2->get_tipo() << "]" << "\n";
	return false;
	break;
}

}



void colisor::verificar_multiplas_colisoes(lista<objeto*> & objs,lista<objetos_colidindo> &to_ret) {
	
	for (lista<objeto*>::iterator it = objs.begin(); it != objs.end(); ++it) {
		for (lista<objeto*>::iterator it_2 = lista<objeto*>::iterator::get_prox(it); it_2 != objs.end(); ++it_2) {

			if (verificar_colisao((**it)->get_hitbox(), (**it_2)->get_hitbox())) {
				if (**it != **it_2) {
					objetos_colidindo coli(**it, **it_2);
					to_ret.adicionar(coli);
				}

			}
			
		}

	}
	
}

	void objetos_colidindo::chamar_tratamento() {
	 obj1->tratar_colisao(obj2); obj2->tratar_colisao(obj1); 
	}






bool colisor::colisao_ponto_retangulo(geometrico* g1, geometrico* g2) {
	retangulo* ret = (g1->get_tipo() == GEO_RETANGULO)? (retangulo*)g1 : (retangulo*)g2;
	ponto* pont = (g1->get_tipo() == GEO_PONTO) ? (ponto*)g1 : (ponto*)g2;

	ponto p1 = ret->get_p1();
	ponto p2 = ret->get_p2();

	int32_t min_x = (p1.get_x() < p2.get_x()) ? p1.get_x() : p2.get_x();
	int32_t max_x = (p1.get_x() > p2.get_x()) ? p1.get_x() : p2.get_x();
	int32_t min_y = (p1.get_y() < p2.get_y()) ? p1.get_y() : p2.get_y();
	int32_t max_y = (p1.get_y() > p2.get_y()) ? p1.get_y() : p2.get_y();

	int32_t px = pont->get_x();
	int32_t py = pont->get_y();

	return (px >= min_x && px <= max_x && py >= min_y && py <= max_y);

}


bool colisor::colisao_retangulo_retangulo(geometrico* g1, geometrico* g2) {
	auto* r1 = static_cast<retangulo*>(g1);
	auto* r2 = static_cast<retangulo*>(g2);

	ponto a1 = r1->get_p1(), a2 = r1->get_p2();
	ponto b1 = r2->get_p1(), b2 = r2->get_p2();

	//sem colisão se um estiver inteiramente à esquerda, direita, acima ou abaixo
	return !(a2.get_x() <= b1.get_x() || a1.get_x() >= b2.get_x() || a2.get_y() <= b1.get_y() || a1.get_y() >= b2.get_y());
}