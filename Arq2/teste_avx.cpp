#include <immintrin.h>
#include <iostream>
#include <array>

// Soma de dois vetores float com AVX
void soma_vetores_avx(const float* a, const float* b, float* resultado) {
    __m256 va = _mm256_loadu_ps(a);        // carrega 8 floats de a
    __m256 vb = _mm256_loadu_ps(b);        // carrega 8 floats de b
    __m256 vsoma = _mm256_add_ps(va, vb);  // soma vetorial
    _mm256_storeu_ps(resultado, vsoma);    // armazena resultado
}

int main() {
    alignas(32) std::array<float, 8> a = {1,2,3,4,5,6,7,8};
    alignas(32) std::array<float, 8> b = {8,7,6,5,4,3,2,1};
    alignas(32) std::array<float, 8> resultado;

    soma_vetores_avx(a.data(), b.data(), resultado.data());

    std::cout << "Resultado da soma AVX: ";
    for (float val : resultado) std::cout << val << " ";
    std::cout << std::endl;
}