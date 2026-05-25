#include <iostream>
#include <algorithm>
#include <string>
#include <stdexcept>
#include <queue>

typedef std::string TChave;
typedef float TValor;

class NohAVL;

class AVL {
public:
    AVL();
    ~AVL();
    TValor& Valor(TChave chave);
    void EscreverEmOrdem();  // Adicionado método público para escrever em ordem
    void EscreverNivelANivel(std::ostream& saida);
    void Inserir(TChave chave, const TValor& valor);
    bool ConferirLigacoes();
    void Remover(TChave chave);
private:
    NohAVL* mPtRaiz;
};

class NohAVL {
    friend std::ostream& operator<<(std::ostream& saida, NohAVL* ptNoh);
    friend void AVL::EscreverNivelANivel(std::ostream& saida);
public:
    NohAVL(TChave c, const TValor& v);
    ~NohAVL();
    void DesalocarFilhosRecursivo();
    NohAVL* InserirRecursivo(NohAVL* ptNoh);
    NohAVL* MenorRecursivo();
    NohAVL* RemoverRecursivo(TChave chave);
    TValor& Valor(TChave chave);
    void EscreverEmOrdem();  // Adicionado método para escrever em ordem
private:
    NohAVL* ArrumarBalanceamento();
    void AtualizarAltura();
    int FatorBalanceamento();
    NohAVL* RotacionarEsquerda();
    NohAVL* RotacionarDireita();
    TChave mChave;
    TValor mValor;
    NohAVL* mPtEsq;
    NohAVL* mPtDir;
    NohAVL* mPtPai;
    unsigned int mAltura;
};

NohAVL::NohAVL(TChave c, const TValor& v)
    : mChave(c), mValor(v), mPtEsq(nullptr), mPtDir(nullptr), mPtPai(nullptr), mAltura(1) {
}

NohAVL::~NohAVL() {
    DesalocarFilhosRecursivo();
}

void NohAVL::DesalocarFilhosRecursivo() {
    if (mPtEsq) {
        mPtEsq->DesalocarFilhosRecursivo();
        delete mPtEsq;
    }
    if (mPtDir) {
        mPtDir->DesalocarFilhosRecursivo();
        delete mPtDir;
    }
}

void NohAVL::AtualizarAltura() {
    unsigned int alturaEsq = (mPtEsq ? mPtEsq->mAltura : 0);
    unsigned int alturaDir = (mPtDir ? mPtDir->mAltura : 0);
    mAltura = std::max(alturaEsq, alturaDir) + 1;
}

int NohAVL::FatorBalanceamento() {
    return (mPtEsq ? mPtEsq->mAltura : 0) - (mPtDir ? mPtDir->mAltura : 0);
}

NohAVL* NohAVL::RotacionarDireita() {
    NohAVL* novoRaiz = mPtEsq;
    mPtEsq = novoRaiz->mPtDir;
    if (mPtEsq) mPtEsq->mPtPai = this;
    novoRaiz->mPtDir = this;
    novoRaiz->mPtPai = mPtPai;
    mPtPai = novoRaiz;
    AtualizarAltura();
    novoRaiz->AtualizarAltura();
    return novoRaiz;
}

NohAVL* NohAVL::RotacionarEsquerda() {
    NohAVL* novoRaiz = mPtDir;
    mPtDir = novoRaiz->mPtEsq;
    if (mPtDir) mPtDir->mPtPai = this;
    novoRaiz->mPtEsq = this;
    novoRaiz->mPtPai = mPtPai;
    mPtPai = novoRaiz;
    AtualizarAltura();
    novoRaiz->AtualizarAltura();
    return novoRaiz;
}

NohAVL* NohAVL::ArrumarBalanceamento() {
    AtualizarAltura();
    int fator = FatorBalanceamento();

    if (fator > 1) {
        if (mPtEsq && mPtEsq->FatorBalanceamento() < 0) {
            mPtEsq = mPtEsq->RotacionarEsquerda();
        }
        return RotacionarDireita();
    }
    if (fator < -1) {
        if (mPtDir && mPtDir->FatorBalanceamento() > 0) {
            mPtDir = mPtDir->RotacionarDireita();
        }
        return RotacionarEsquerda();
    }
    return this;
}

NohAVL* NohAVL::InserirRecursivo(NohAVL* ptNoh) {
    if (mChave < ptNoh->mChave) {
        if (mPtEsq == nullptr) {
            mPtEsq = ptNoh;
            ptNoh->mPtPai = this;
        } else {
            mPtEsq = mPtEsq->InserirRecursivo(ptNoh);
        }
    } else {
        if (mPtDir == nullptr) {
            mPtDir = ptNoh;
            ptNoh->mPtPai = this;
        } else {
            mPtDir = mPtDir->InserirRecursivo(ptNoh);
        }
    }

    return ArrumarBalanceamento();
}

NohAVL* NohAVL::MenorRecursivo() {
    return mPtEsq ? mPtEsq->MenorRecursivo() : this;
}

NohAVL* NohAVL::RemoverRecursivo(TChave chave) {
    if (chave < mChave) {
        if (mPtEsq != nullptr) {
            mPtEsq = mPtEsq->RemoverRecursivo(chave);
        }
    } else if (chave > mChave) {
        if (mPtDir != nullptr) {
            mPtDir = mPtDir->RemoverRecursivo(chave);
        }
    } else {
        if (mPtEsq == nullptr) {
            NohAVL* temp = mPtDir;
            delete this;
            return temp;
        } else if (mPtDir == nullptr) {
            NohAVL* temp = mPtEsq;
            delete this;
            return temp;
        }
        NohAVL* substituto = mPtDir->MenorRecursivo();
        mChave = substituto->mChave;
        mValor = substituto->mValor;
        mPtDir = mPtDir->RemoverRecursivo(substituto->mChave);
    }
    return ArrumarBalanceamento();
}

TValor& NohAVL::Valor(TChave chave) {
    if (chave == mChave) {
        return mValor;
    } else if (chave < mChave) {
        if (mPtEsq != nullptr) {
            return mPtEsq->Valor(chave);
        } else {
            throw std::runtime_error("Chave não encontrada.");
        }
    } else {
        if (mPtDir != nullptr) {
            return mPtDir->Valor(chave);
        } else {
            throw std::runtime_error("Chave não encontrada.");
        }
    }
}

void NohAVL::EscreverEmOrdem() {
    if (mPtEsq != nullptr) mPtEsq->EscreverEmOrdem();
    std::cout << this << ' ';
    if (mPtDir != nullptr) mPtDir->EscreverEmOrdem();
}

std::ostream& operator<<(std::ostream& saida, NohAVL* ptNoh) {
    if (ptNoh == nullptr) {
        saida << "[]";
    } else {
        saida << '[' << ptNoh->mAltura << ':' << ptNoh->mChave << '/' << ptNoh->mValor << ']';
    }
    return saida;
}

AVL::AVL() : mPtRaiz(nullptr) {
}

AVL::~AVL() {
    if (mPtRaiz != nullptr) {
        mPtRaiz->DesalocarFilhosRecursivo();
        delete mPtRaiz;
    }
}

TValor& AVL::Valor(TChave chave) {
    if (mPtRaiz == nullptr) {
        throw std::runtime_error("Tentativa de buscar valor numa árvore vazia.");
    }
    return mPtRaiz->Valor(chave);
}

void AVL::EscreverEmOrdem() {
    if (mPtRaiz != nullptr) {
        mPtRaiz->EscreverEmOrdem();
        std::cout << std::endl;
    } else {
        std::cout << "Árvore vazia\n";
    }
}

void AVL::EscreverNivelANivel(std::ostream& saida) {
    if (mPtRaiz == nullptr) {
        saida << "Árvore vazia\n";
        return;
    }
    
    std::queue<NohAVL*> filhos;
    NohAVL* fimDeNivel = new NohAVL(TChave(), TValor());
    filhos.push(mPtRaiz);
    filhos.push(fimDeNivel);
    
    while (!filhos.empty()) {
        NohAVL* ptNoh = filhos.front();
        filhos.pop();
        
        if (ptNoh == fimDeNivel) {
            saida << "\n";
            if (!filhos.empty()) {
                filhos.push(fimDeNivel);
            }
        } else {
            saida << ptNoh << ' ';
            if (ptNoh != nullptr) {
                filhos.push(ptNoh->mPtEsq);
                filhos.push(ptNoh->mPtDir);
            }
        }
    }
    
    delete fimDeNivel;
}

void AVL::Inserir(TChave chave, const TValor& valor) {
    NohAVL* novoNoh = new NohAVL(chave, valor);
    if (mPtRaiz == nullptr) {
        mPtRaiz = novoNoh;
    } else {
        mPtRaiz = mPtRaiz->InserirRecursivo(novoNoh);
    }
}

void AVL::Remover(TChave chave) {
    if (mPtRaiz == nullptr) {
        throw std::runtime_error("Tentativa de remover elemento de uma árvore vazia.");
    }
    mPtRaiz = mPtRaiz->RemoverRecursivo(chave);
}

bool AVL::ConferirLigacoes() {
    // Implemente a conferência das ligações se necessário.
    return true;
}

int main() {
    AVL minhaArvore;
    char opcao;
    TChave chave;
    TValor valor;
    
    do {
        std::cin >> opcao;
        switch (opcao) {
            case 'i': // Inserir
                std::cin >> chave >> valor;
                minhaArvore.Inserir(chave, valor);
                break;
            case 'r': // Remover
                try {
                    std::cin >> chave;
                    minhaArvore.Remover(chave);
                } catch (std::runtime_error& erro) {
                    std::cerr << erro.what() << std::endl;
                }
                break;
            case 'b': // Buscar
                try {
                    std::cin >> chave;
                    valor = minhaArvore.Valor(chave);
                    std::cout << valor << std::endl;
                } catch (std::runtime_error& erro) {
                    std::cerr << erro.what() << std::endl;
                }
                break;
            case 'e': // Escrever em ordem
                minhaArvore.EscreverEmOrdem();  // Usa o método público
                break;
            case 'f': // Finalizar o programa
                // Nenhuma ação necessária para finalizar o programa
                break;
            default:
                std::cerr << "Opção inválida\n";
        }
    } while (opcao != 'f');
    
    return 0;
}
