#pragma once


#ifndef LISTA_H
#define LISTA_H
#include<inttypes.h>


template <typename T>
class lista;

template <typename T>
class iterator;

template <typename T>
class node {
private:
	T val;
	node<T>* prox;
	node<T>* prev;
public:
	node(T val_) { val = val_; prox = NULL; prev = NULL; }
	T* get_val() { return *val; }
	friend class lista<T>;
	friend class iterator<T>;
};




/************************************************/
template <typename T>
class lista {
	node<T>* inicio;
	int32_t tamanho;
public:
	lista();
	//adicionar objeto a lista por copia
	void adicionar(T val);
	void remover(node<T>* alvo);
	int32_t get_tamanho() { return tamanho;}
	bool lista_vazia() { return inicio == NULL; }
	void limpar();
	~lista();
	class iterator {
		node<T>* atual;

	public:
		iterator(node<T>* ptr) : atual(ptr) {}

		// Acessa o valor do nó
		T* operator*() { return &atual->val; }  // Ponteiro

		// Acessa membros do valor
		T* operator->() {
			return &atual->val;
		}

		// Avança para o próximo nó
		iterator& operator++() {
			atual = atual->prox;
			return *this;
		}

		// Compara dois iteradores
		bool operator!=(const iterator& outro) const {
			return atual != outro.atual;
		}

		bool operator==(const iterator& outro) const {
			return atual == outro.atual;
		}

		static iterator get_prox(iterator it) { return iterator(it.atual->prox); }
	};

	iterator begin() {
		return iterator(inicio);
	}

	iterator end() {
		return iterator(nullptr);
	}

};



template <typename T>
void lista<T>::limpar() {
	while (inicio != NULL) {
		remover(inicio);
	}
	tamanho = 0;
}


/************************************************/

template <typename T>
lista<T>::lista() {
	inicio = NULL;
	tamanho = 0;
}
/************************************************/

template <typename T>
void lista<T>::adicionar(T val){
	node<T>* toadd = new node<T>(val);

	if (toadd != NULL) {
		toadd->prox = this->inicio;
		if (this->inicio)
		{
			this->inicio->prev = toadd;
		}
		this->inicio = toadd;
		tamanho++;
	}
}
/************************************************/
template <typename T>
void lista<T>::remover(node<T>* alvo) {
	if (alvo != NULL)
	{
		if (alvo == inicio) {
			inicio = alvo->prox;
			delete alvo;
		}
		else {
			node<T>* anterior_alvo = alvo->prev;
			anterior_alvo->prox = alvo->prox;
			delete alvo;
		}
	}
}
/************************************************/
template <typename T>
lista<T>::~lista() {
	while (inicio != NULL) {
		remover(inicio);
	}
}


#endif // !FILA_H
