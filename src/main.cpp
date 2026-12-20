#include <SDL3/SDL.h>
#include <iostream>
#include "Estruturas/fila.h"
using namespace std;

int main(int argc, char* argv[]) {
    fila<int> Fila;
    Fila.enfilerar(9);
    Fila.enfilerar(2);
    Fila.imprimir();
    Fila.desenfileirar();
    system("cls");
    Fila.imprimir();
    return 0;
}