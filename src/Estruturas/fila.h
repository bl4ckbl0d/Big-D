//
// Created by Gustyking on 20/12/2026.
//

#ifndef BIG_D_FILA_H
#define BIG_D_FILA_H
#include<cstdlib>
#include<iostream>
template <typename T>
class No {
public:
    T valor;
    No* prox;
};

template <typename T>
class fila {
public:
    No<T>* inicio = nullptr;
    No<T>* ultimo = nullptr;

    void enfilerar(T val){
        if (inicio == nullptr && ultimo == nullptr) {
            No<T>* no = (No<T>*)malloc(sizeof(No<T>));
            no->valor = val;
            no->prox = nullptr;
            ultimo = no;
            inicio = no;
        } else {
            No<T>* no = (No<T>*)malloc(sizeof(No<T>));
            no->valor = val;
            no->prox = nullptr;
            ultimo->prox = no;
        }
    }
    void desenfileirar() {
        if (inicio->prox != nullptr) {
            No<T>* aux  = inicio;
            inicio = inicio->prox;
            free(aux);
        } else {
            free(inicio);
            inicio = nullptr;

        }
    }
    void imprimir() {
        for (No<T>* aux = inicio; aux != nullptr; aux = aux->prox) {
            std::cout << aux->valor << std::endl;
        }
    }
    ~fila() {
        No<T>* aux;
        while (inicio != nullptr) {
            aux = inicio;
            inicio  = inicio->prox;
            free(aux);
        }
    }
};


#endif //BIG_D_FILA_H