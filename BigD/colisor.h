#pragma once



#ifndef COLISOR_H
#define COLISOR_H
class geometrico;

class colisor {
	static bool colisao_ponto_retangulo(geometrico * g1, geometrico * g2);

public:

	static bool verificar_colisao(geometrico* g1, geometrico* g2);
};





#endif // !COLISOR_H
