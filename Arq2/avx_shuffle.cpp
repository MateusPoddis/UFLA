#include <immintrin.h>
#include <iostream>

using namespace std;

int main() {

    alignas(32) float dados1[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    alignas(32) float dados2[8] = {10, 20, 30, 40, 50, 60, 70, 80};
    alignas(32) float resultado[8];

    // Carrega os vetores em registradores AVX
    __m256 v1 = _mm256_load_ps(dados1);
    __m256 v2 = _mm256_load_ps(dados2);

    // Aplica shuffle em v1 (troca pares nos blocos de 128 bits)
    __m256 v1_embaralhado = _mm256_shuffle_ps(v1, v1, 0xB1);

    // Soma vetorial: resultado = shuffle(v1) + v2
    __m256 vsoma = _mm256_add_ps(v1_embaralhado, v2);

    // Armazena resultado na memória
    _mm256_store_ps(resultado, vsoma);

    // Imprime o vetor resultado
    cout << "Resultado da shuffle + soma (AVX): ";
    for (int i = 0; i < 8; i++) {
        cout << resultado[i] << " ";
    }
    cout << endl;

    return 0;
}

// g++ -O2 -mavx -std=c++17 -o avx_shuffle avx_shuffle.cpp
// ./avx_shuffle