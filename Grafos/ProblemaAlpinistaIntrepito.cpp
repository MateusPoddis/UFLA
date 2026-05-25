#include <iostream>
#include <vector>
#include <unordered_map>
#include <set>
using namespace std;

// Estrutura para armazenar as trilhas
struct Trail {
    int destination;
    int energy;
};

// Função para encontrar o LCA de dois nós na árvore
int find_lca(int u, int v, const vector<vector<int>>& parent, const vector<int>& depth) {
    if (depth[u] < depth[v]) swap(u, v);
    while (depth[u] > depth[v]) u = parent[u][0];
    while (u != v) {
        u = parent[u][0];
        v = parent[v][0];
    }
    return u;
}

// Função para calcular a energia mínima necessária para visitar todos os amigos
int calculate_min_energy(int N, const vector<int>& friends, const unordered_map<int, vector<Trail>>& graph) {
    vector<int> depth(N + 1, 0);
    vector<vector<int>> parent(N + 1, vector<int>(1, 0));
    vector<int> energy_cost(N + 1, 0);
    vector<bool> visited(N + 1, false);
    
    // DFS para calcular os pais e profundidades dos nós
    function<void(int, int)> dfs = [&](int node, int par) {
        visited[node] = true;
        for (const auto& trail : graph.at(node)) {
            if (!visited[trail.destination]) {
                parent[trail.destination][0] = node;
                depth[trail.destination] = depth[node] + 1;
                energy_cost[trail.destination] = trail.energy;
                dfs(trail.destination, node);
            }
        }
    };
    
    dfs(1, -1);
    
    // Encontrar o LCA de todos os amigos
    int lca = friends[0];
    for (int i = 1; i < friends.size(); ++i) {
        lca = find_lca(lca, friends[i], parent, depth);
    }
    
    // Calcular a energia total necessária
    int total_energy = 0;
    set<int> visited_points;
    for (int friend_loc : friends) {
        int current = friend_loc;
        while (current != lca && visited_points.find(current) == visited_points.end()) {
            visited_points.insert(current);
            total_energy += energy_cost[current];
            current = parent[current][0];
        }
    }
    
    return total_energy;
}

int main() {
    int N, F;
    cin >> N >> F;

    unordered_map<int, vector<Trail>> graph;
    for (int i = 0; i < N - 1; ++i) {
        int A, B, C;
        cin >> A >> B >> C;
        graph[A].push_back({B, C});
        graph[B].push_back({A, C});
    }

    vector<int> friends(F);
    for (int i = 0; i < F; ++i) {
        cin >> friends[i];
    }

    int total_energy = calculate_min_energy(N, friends, graph);

    cout << total_energy << endl;
    return 0;
}