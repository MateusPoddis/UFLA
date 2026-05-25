#include <immintrin.h>
#include <iostream>
#include <array>

float produto_escalar_fma(const float* a, const float* b) {
    __m256 va = _mm256_loadu_ps(a);
    __m256 vb = _mm256_loadu_ps(b);
    __m256 vfma = _mm256_fmadd_ps(va, vb, _mm256_setzero_ps()); // a*b + 0
    alignas(32) std::array<float, 8> temp;
    _mm256_storeu_ps(temp.data(), vfma);

    float resultado = 0.0f;
    for (float val : temp) resultado += val;
    return resultado;
}

int main() {
    alignas(32) std::array<float, 8> a = {1, 2, 3, 4, 5, 6, 7, 8};
    alignas(32) std::array<float, 8> b = {1, 1, 1, 1, 1, 1, 1, 1};

    float resultado = produto_escalar_fma(a.data(), b.data());
    std::cout << "Produto escalar (FMA): " << resultado << '\n';
}