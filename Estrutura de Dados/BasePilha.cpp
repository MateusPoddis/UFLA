#include <iostream>
using namespace std;

class noh{
    friend class pilha;
    private:
        int valor;
        noh *proximo;
    
    public:
        noh(int valor);
};

noh::noh(int valor){
    this->valor = valor;
    proximo = NULL;
}

class pilha{
    
    private:
        noh *topo;
        int tamanho;
    
    public:
        pilha();
        ~pilha();
        int mtamanho();
        void limparpilha();
        void empilha(int valor);
        int desempilha();
        bool vazia();
    
};

pilha::pilha(){
    topo= NULL;
    tamanho = 0;
}

pilha::~pilha(){
    limparpilha();
}

void pilha::limparpilha(){
    while(not vazia()){
        desempilha();
    }
}

int pilha::desempilha(){
    int mValor = topo->valor;
    noh *temp = topo;
    topo= topo->proximo;
    delete temp;
    tamanho--;
    return mValor;
    
}

int pilha::mtamanho(){
    return tamanho;
}

void pilha::empilha(int valor){
    noh *novo = new noh(valor);
    novo->proximo = topo;
    topo = novo;
    tamanho++;
}

bool pilha::vazia(){
    return (tamanho == 0);
}

int main(){
    pilha o1;
    int num;
    cin>> num;
    
    while(num>-1){
        o1.empilha(num);
        cin>>num;
    }
    
    while(not o1.vazia()){
        cout << o1.desempilha()<< " ";
    }
    cout<<endl;
    return 0;
}
