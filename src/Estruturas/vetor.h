//
// Created by Gustyking on 20/12/2026.
//

#ifndef BIG_D_VETOR_H
#define BIG_D_VETOR_H
#include <cstdlib>
#include <new>

template <typename T>
class vetor {
private:
    T* dados = nullptr;
    int capacidade = 0;

public:
    explicit vetor(int tamanho) : capacidade(tamanho) {
        if (capacidade > 0) {
            dados = static_cast<T*>(std::malloc(static_cast<std::size_t>(capacidade) * sizeof(T)));
        }

    }
    ~vetor() {
        std::free(dados);
        dados = nullptr;
        capacidade = 0;
    }
    T& operator[](int i) { return dados[i]; }
    const T& operator[](int i) const { return dados[i]; }
    int tamanho() const { return capacidade; }
};


#endif //BIG_D_VETOR_H