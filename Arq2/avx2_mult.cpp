#include <immintrin.h>
#include <iostream>

using namespace std;

int main() {
    // Vetores inteiros (8 elementos de 32 bits)
    alignas(32) int a[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    alignas(32) int b[8] = {8, 7, 6, 5, 4, 3, 2, 1};
    alignas(32) int resultado[8];

    // Carrega os vetores nos registradores AVX2
    __m256i va = _mm256_load_si256((__m256i*)a);
    __m256i vb = _mm256_load_si256((__m256i*)b);

    // Multiplicação vetorial: a[i] * b[i]
    __m256i vmult = _mm256_mullo_epi32(va, vb);

    // Armazena resultado na memória
    _mm256_store_si256((__m256i*)resultado, vmult);

    // Imprime resultado
    cout << "Resultado da multiplicação (AVX2): ";
    for (int i = 0; i < 8; i++) {
        cout << resultado[i] << " ";
    }
    cout << endl;

    return 0;
}

// g++ -O2 -mavx2 -std=c++17 -o avx2_mult avx2_mult.cpp
// ./avx2_mult