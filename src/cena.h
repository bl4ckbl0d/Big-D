


#ifndef CENA_H
#define CENA_H
#include"objeto.h"
#include"Estruturas/lista.h"
#include"estado_jogo.h"
#include"colisor.h"
/*Uma cena é o principal elemento do jogo, responsavel por atualizar os cenarios e comportar os objetos
*toda cena possui um x de objetos presentes, podendo de colidiveis ou nao
*/

class cena {
private:
	estado_jogo* estado;
	lista<objeto*> objetos_estaticos;//objetos nao colidiveis
	lista<objeto*> objetos_dinamicos;//objetos colidiveis
	lista<objetos_colidindo> objetos_coli;
	objeto* background;
public:
	void set_estado_jogo(estado_jogo* estado);
	void adicionar_objeto(objeto* obj, obj_colide tipo);//obj_colide-> se objeto é colidivel ou nao
	void remover_objeto(node<objeto*>* alvo);
	void set_background(objeto* background);//so pode haver um, caso *background!=NULL, sera deletado
	cena() :estado(NULL), objetos_estaticos(), objetos_dinamicos(), background(NULL), objetos_coli() {}
	~cena() { objetos_estaticos.limpar(); objetos_dinamicos.limpar(); objetos_coli.limpar(); delete background; }
	void atualizar_objs();//chama atualizar de todos os objetos
	void tratar_eventos(SDL_Event* evt);//chama tratar evento de todos objetos
	void verificar_colisao();//verifica colisao da lista de objetos colidives
	virtual void criar_cena() = 0;
};






#endif