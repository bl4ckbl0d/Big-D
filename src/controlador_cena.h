

#ifndef CONTROLADOR_CENA
#define CONTROLADOR_CENA
#include"cena.h"



class controlador_cena {
private:
	static cena* cena_atual;
	static cena* proxima_cena;
public:
	static void iniciar(cena* cena_inicial);
	static void trocar_cena(cena* cena);//verifica se existe proxima cena, caso sim deleta cena atual, cria a proxima e deleta a atual se as duas forem verdadeiras, n faz nada
	static void atualizar_cena(); //chama atualizar da cena atual
	static void colisao_cena();//chama tratamento de colisao da cena atual
	static void tratar_cena(SDL_Event * e);//chama tratador de ventos da cena atual
	static void atualizar_controlador();//verifica se é pra trocar de cena, se sim deleta antiga e troca
};












#endif // !CONTROLADOR_CENA
