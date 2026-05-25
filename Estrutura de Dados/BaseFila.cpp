#include <iostream>
using namespace std;

class noh{
    friend class fila;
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

class fila{
    
    private:
        noh *mInicio;
        noh *mFim;
        int tamanho;
    
    public:
        fila();
        ~fila();
        int mtamanho();
        void limparfila();
        void enfileira(int valor);
        int desenfileira();
        bool vazia();
    
};

fila::fila(){
    mInicio= NULL;
    mFim= NULL;
    tamanho = 0;
}

fila::~fila(){
    limparfila();
}

void fila::limparfila(){
    while(not vazia()){
        desenfileira();
    }
}

int fila::desenfileira(){
    int mValor = mInicio->valor;
    noh *temp = mInicio;
    mInicio= mInicio->proximo;
    delete temp;
    tamanho--;
    if(tamanho == 0){
		mFim = NULL;
	}
    return mValor;    
}

int fila::mtamanho(){
    return tamanho;
}

void fila::enfileira(int valor){
    noh *novo = new noh(valor);
    if(tamanho==0){
		mInicio = novo;
	}else{
    mFim->proximo = novo;
	}
    mFim = novo;
    tamanho++;
}

bool fila::vazia(){
    return (tamanho == 0);
}

int main(){
    fila f1;
    int num;
    cin>> num;
    
    while(num>-1){
        f1.enfileira(num);
        cin>>num;
    }
    
    while(not f1.vazia()){
        cout << f1.desenfileira()<< " ";
    }
    cout<<endl;
    return 0;
}
