//
// Created by Gustyking on 20/12/2026.
//

#ifndef BIG_D_FILA_H
#define BIG_D_FILA_H


template <typename T>
class no {
private:
	T valor;
	no* prox;
public:
	T* getVal(){return &valor);
};


template <typename T>
class fila {
private:
	no<T>* inicio;
	no<T>* fim;
	int count;
public:
	fila();
	void enfileirar(T val);

};

template <typename T>
fila::fila() {
	this->inicio = NULL;
	this->fim = NULL;
	return;
}

void fila::enfileirar(T val) {
	if (this->inicio == NULL) {

	}
}





#endif //BIG_D_FILA_H