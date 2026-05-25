#include <iostream>
#include <stdexcept>
using namespace std;

typedef int dado;

class pilhav{
	private:
		dado *dados;
		int tamanho;
		int capacidade;
		int PosTopo;
	public:
		pilhav();
		~pilhav();
		void empilha(dado valor);
		dado desempilha();
		dado espia();
		void depura();
		void info();
		void mostrardados();
}; 

pilhav::pilhav(){
	capacidade = 20;
	tamanho = 0;
	PosTopo = -1;
	dados = new dado [capacidade];
}

pilhav::~pilhav(){
	delete[] dados;
}

void pilhav::empilha(dado valor){

	dados[tamanho] = valor;
	tamanho++;
	PosTopo++;
}

dado pilhav::desempilha(){
	tamanho--;
	PosTopo--;
	return dados[tamanho];
}

dado pilhav::espia(){
	return dados[PosTopo];
}

void pilhav::depura(){
	for(int i=0; i<tamanho;i++){
		cout<<dados[i]<<" ";
	}
	cout<<endl;
}

void pilhav::mostrardados(){
	cout<<tamanho<<" "<<PosTopo;
}

int main(){
    pilhav pilha;
    dado num;
    int i;
    
    for(i= 0; i<5; i++){
		cin>>num;
		pilha.empilha(num);
	}
    
    for(i= 0; i<3; i++){
		cout<<pilha.desempilha()<<" ";
	}   
	cout<<endl;
	
	for(i= 0; i<4; i++){
		cin>>num;
		pilha.empilha(num);
	}
	
	for(i= 0; i<3; i++){
		cout<<pilha.desempilha()<<" ";
	}   
	cout<<endl;
	
	cout<<pilha.espia()<<endl;
	pilha.depura();
    pilha.mostrardados();
        
    return 0;
};
