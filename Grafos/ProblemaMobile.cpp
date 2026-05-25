#include <iostream>
#include <vector>
#include <unordered_map>
#include <set>

using namespace std;

unordered_map<int, vector<int>> arvore; // Representação da estrutura do móbile
unordered_map<int, int> tamanhoSubarvore; // Armazena o tamanho de cada subárvore
bool balanceado = true; // Variável para indicar se o móbile está balanceado

// Função para calcular o tamanho de cada subárvore usando busca em profundidade (DFS)
int calcularTamanho(int peca) {
    int tamanho = 1; // Conta a própria peça
    set<int> tamanhosSubmoveis; // Guarda os tamanhos dos sub-móbiles

    for (int subpeca : arvore[peca]) {
        int tamanhoSubpeca = calcularTamanho(subpeca);
        tamanho += tamanhoSubpeca;
        tamanhosSubmoveis.insert(tamanhoSubpeca);
    }

    tamanhoSubarvore[peca] = tamanho;

    // Se os sub-móbiles tiverem tamanhos diferentes, o móbile não está balanceado
    if (tamanhosSubmoveis.size() > 1) {
        balanceado = false;
    }

    return tamanho;
}

int main() {
    int numPecas;
    cin >> numPecas; // Número total de peças no móbile

    int raiz = -1; // A peça raiz será aquela pendurada na argola (peça 0)
    unordered_map<int, int> pai; // Mapeia cada peça para sua peça-pai

    for (int i = 0; i < numPecas; i++) {
        int peca, pecaPai;
        cin >> peca >> pecaPai;

        if (pecaPai == 0) {
            raiz = peca; // Identificamos a peça raiz
        } else {
            arvore[pecaPai].push_back(peca); // Criamos a relação de pai para filho
            pai[peca] = pecaPai;
        }
    }

    // Se nenhuma peça foi identificada como raiz, o móbile está mal balanceado
    if (raiz == -1) {
        cout << "mal" << endl;
        return 0;
    }

    // Executa a DFS a partir da raiz para calcular tamanhos das subárvores
    calcularTamanho(raiz);

    // Exibe o resultado final
    if (balanceado) {
        cout << "bem" << endl;
    } else {
        cout << "mal" << endl;
    }

    return 0;
}
