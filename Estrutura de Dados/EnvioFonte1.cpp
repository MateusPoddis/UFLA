#include <iostream>
using namespace std;

class No {
public:
    int chave;
    No* esquerda;
    No* direita;

    No(int k) : chave(k), esquerda(nullptr), direita(nullptr) {}
};

class ArvoreBinariaBusca {
private:
    No* raiz;

    No* inserir(No* no, int chave) {
        if (no == nullptr) {
            return new No(chave);
        }
        if (chave < no->chave) {
            no->esquerda = inserir(no->esquerda, chave);
        } else {
            no->direita = inserir(no->direita, chave);
        }
        return no;
    }

    No* remover(No* no, int chave, bool &encontrado) {
        if (no == nullptr) {
            return nullptr;
        }
        if (chave < no->chave) {
            no->esquerda = remover(no->esquerda, chave, encontrado);
        } else if (chave > no->chave) {
            no->direita = remover(no->direita, chave, encontrado);
        } else {
            encontrado = true;
            if (no->esquerda == nullptr) {
                No* temp = no->direita;
                delete no;
                return temp;
            } else if (no->direita == nullptr) {
                No* temp = no->esquerda;
                delete no;
                return temp;
            }

            No* temp = encontrarMinimo(no->direita);
            no->chave = temp->chave;
            no->direita = remover(no->direita, temp->chave, encontrado);
        }
        return no;
    }

    No* encontrarMinimo(No* no) {
        while (no->esquerda != nullptr) {
            no = no->esquerda;
        }
        return no;
    }

    void imprimirEmOrdem(No* no, int nivel) {
        if (no != nullptr) {
            imprimirEmOrdem(no->esquerda, nivel + 1);
            cout << no->chave << '/' << nivel << ' ';
            imprimirEmOrdem(no->direita, nivel + 1);
        }
    }

    void imprimirPreOrdem(No* no, int nivel) {
        if (no != nullptr) {
            cout << no->chave << '/' << nivel << ' ';
            imprimirPreOrdem(no->esquerda, nivel + 1);
            imprimirPreOrdem(no->direita, nivel + 1);
        }
    }

    void liberar(No* no) {
        if (no != nullptr) {
            liberar(no->esquerda);
            liberar(no->direita);
            delete no;
        }
    }

public:
    ArvoreBinariaBusca() : raiz(nullptr) {}

    ~ArvoreBinariaBusca() {
        liberar(raiz);
    }

    void inserir(int chave) {
        raiz = inserir(raiz, chave);
    }

    void remover(int chave) {
        bool encontrado = false;
        raiz = remover(raiz, chave, encontrado);
        if (!encontrado) {
            cout << "ERRO" << endl;
        }
    }

    void imprimirEmOrdem() {
        imprimirEmOrdem(raiz, 0);
        cout << endl;
    }

    void imprimirPreOrdem() {
        imprimirPreOrdem(raiz, 0);
        cout << endl;
    }
};

int main() {
    ArvoreBinariaBusca arvore;
    char comando;
    int chave;

    while (cin >> comando) {
        if (comando == 'f') {
            break;
        }

        switch (comando) {
            case 'i':
                cin >> chave;
                arvore.inserir(chave);
                break;
            case 'r':
                cin >> chave;
                arvore.remover(chave);
                break;
            case 'o':
                arvore.imprimirEmOrdem();
                break;
            case 'p':
                arvore.imprimirPreOrdem();
                break;
            default:
                break;
        }
    }

    return 0;
}

