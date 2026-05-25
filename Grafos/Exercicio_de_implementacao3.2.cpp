#include <iostream>
#include <vector>
#include <algorithm>
#include <cstring>
using namespace std;

const int MAXN = 12;

// Função para calcular o determinante usando eliminação de Gauss
int determinant(int matrix[MAXN][MAXN], int n) {
    int det = 1;
    for (int i = 0; i < n; i++) {
        if (matrix[i][i] == 0) {
            for (int j = i + 1; j < n; j++) {
                if (matrix[j][i] != 0) {
                    for (int k = 0; k < n; k++) {
                        swap(matrix[i][k], matrix[j][k]);
                    }
                    det = -det;
                    break;
                }
            }
        }

        if (matrix[i][i] == 0) return 0;

        det *= matrix[i][i];
        for (int j = i + 1; j < n; j++) {
            double factor = matrix[j][i] / (double)matrix[i][i];
            for (int k = i; k < n; k++) {
                matrix[j][k] -= factor * matrix[i][k];
            }
        }
    }
    return abs(det);
}

// Função para calcular o número de árvores geradoras usando a matriz Laplaciana
int countSpanningTrees(int n, const vector<pair<int, int>>& edges) {
    int laplacian[MAXN][MAXN] = {0};

    for (const auto& edge : edges) {
        int u = edge.first, v = edge.second;
        laplacian[u][u]++;
        laplacian[v][v]++;
        laplacian[u][v]--;
        laplacian[v][u]--;
    }

    // Criar a matriz reduzida removendo a última linha e coluna
    int reducedLaplacian[MAXN][MAXN];
    for (int i = 1; i < n; i++) {
        for (int j = 1; j < n; j++) {
            reducedLaplacian[i - 1][j - 1] = laplacian[i][j];
        }
    }

    return determinant(reducedLaplacian, n - 1);
}

int main() {
    int N, M;
    while (cin >> N >> M) {
        vector<pair<int, int>> edges;

        // Leitura das arestas
        for (int i = 0; i < M; i++) {
            int A, B;
            cin >> A >> B;
            edges.emplace_back(A, B);
        }

        pair<int, int> bestPair = {-1, -1};
        int maxConfigurations = -1;

        // Testar todos os pares (A, B)
        for (int A = 0; A < N; A++) {
            for (int B = A + 1; B < N; B++) {
                // Verificar se (A, B) já é uma aresta
                if (find(edges.begin(), edges.end(), make_pair(A, B)) != edges.end() ||
                    find(edges.begin(), edges.end(), make_pair(B, A)) != edges.end()) {
                    continue;
                }

                // Adicionar (A, B) temporariamente
                edges.emplace_back(A, B);

                // Calcular o número de árvores geradoras
                int configurations = countSpanningTrees(N, edges);

                // Atualizar o melhor par
                if (configurations > maxConfigurations ||
                    (configurations == maxConfigurations && make_pair(A, B) < bestPair)) {
                    maxConfigurations = configurations;
                    bestPair = {A, B};
                }

                // Remover (A, B)
                edges.pop_back();
            }
        }

        // Imprimir o melhor par
        cout << bestPair.first << " " << bestPair.second << endl;
    }

    return 0;
}










