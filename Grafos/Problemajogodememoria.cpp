#include <iostream>
#include <vector>
#include <map>
#include <cstring>

using namespace std;

const int MAXN = 50000;
const int LOG = 16; // log2(50000) ≈ 15.6

vector<int> adj[MAXN + 1];  // Lista de adjacência
int carta[MAXN + 1];        // Valor da carta em cada posição
int pai[MAXN + 1][LOG];     // Tabela de ancestrais para LCA
int profundidade[MAXN + 1]; // Profundidade dos nós
map<int, pair<int, int>> pares; // Mapeia cada número para suas duas posições

// DFS para calcular profundidade e preencher tabela de ancestrais
void dfs(int u, int p) {
    pai[u][0] = p; // Pai direto

    for (int i = 1; i < LOG; i++) {
        if (pai[u][i - 1] != -1)
            pai[u][i] = pai[pai[u][i - 1]][i - 1]; // DP para ancestrais de 2^i
    }

    for (int v : adj[u]) {
        if (v != p) {
            profundidade[v] = profundidade[u] + 1;
            dfs(v, u);
        }
    }
}

// Encontra o menor ancestral comum (LCA) de u e v
int lca(int u, int v) {
    if (profundidade[u] < profundidade[v]) swap(u, v);
    int diff = profundidade[u] - profundidade[v];

    // Sobe `diff` níveis para igualar profundidade
    for (int i = 0; i < LOG; i++)
        if ((diff >> i) & 1)
            u = pai[u][i];

    if (u == v) return u;

    // Sobe os dois ao mesmo tempo até encontrar o LCA
    for (int i = LOG - 1; i >= 0; i--) {
        if (pai[u][i] != pai[v][i]) {
            u = pai[u][i];
            v = pai[v][i];
        }
    }

    return pai[u][0];
}

// Calcula a distância entre dois nós na árvore
int distancia(int u, int v) {
    int a = lca(u, v);
    return profundidade[u] + profundidade[v] - 2 * profundidade[a];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;

    // Lendo as cartas e armazenando suas posições
    for (int i = 1; i <= N; i++) {
        cin >> carta[i];
        if (pares.count(carta[i]))
            pares[carta[i]].second = i;
        else
            pares[carta[i]] = {i, -1};
    }

    // Lendo as conexões da árvore
    for (int i = 1; i < N; i++) {
        int A, B;
        cin >> A >> B;
        adj[A].push_back(B);
        adj[B].push_back(A);
    }

    // Inicializando a tabela de ancestrais
    memset(pai, -1, sizeof(pai));
    profundidade[1] = 0;
    dfs(1, -1); // Consideramos 1 como raiz

    // Calculando a pontuação máxima
    int pontuacao_maxima = 0;
    for (const auto& par : pares) {
        int u = par.second.first, v = par.second.second;
        if (v != -1) {
            pontuacao_maxima += distancia(u, v);
        }
    }

    cout << pontuacao_maxima << "\n";
    return 0;
}
