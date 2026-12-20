#include "../BigD/colisor.h"
#include "../BigD/geometricos.h"
#include<iostream>


bool colisor::verificar_colisao(geometrico* g1, geometrico* g2) {
#define CHAVE(a, b) ((uint16_t)(((a) << 8) | (b)))
uint16_t chave = CHAVE(g1->get_tipo(), g2->get_tipo());
	switch (chave)
	{
	case CHAVE(GEO_PONTO,GEO_RETANGULO):
	case CHAVE(GEO_RETANGULO,GEO_PONTO):
	{
		return colisao_ponto_retangulo(g1, g2);
		break;
	}

	default:
		std::cout << "\n tratamento de colisao inexistente tipos[" << g1->get_tipo() << "," << g2->get_tipo() << "]" << "\n";
		break;
	}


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
