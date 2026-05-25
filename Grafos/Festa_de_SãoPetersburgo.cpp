#include <iostream>
#include <vector>
#include <queue>

using namespace std;

typedef pair <int,int> ii;

int main (){

	int p, r, a;    // p = pessoas, r = relações, a = amizade necessárias	

	cin >> p >> r >> a;

	int **G = new int* [p];

	for(int i= 0; i < p; i++){
		G[i] = new int [p];		//criação da matrz de adjacencia
	}
	
	for( int i= 0; i < p; i++){
		for( int j= 0; j < p; j++){
				G [i][j] = 0;
		}
	}
		
	int cont= 0, d1, d2;
	vector <ii> R; 	//cria um vetor para contar o numero de amizades de cada convidado
	
	R.assign(p,{0,1});
	
	while ( cont < r){
		cin >> d1 >> d2;		//Lê as relações dos convidados e adiciona na matriz
		R[d1 - 1].first++;			
		R [d2 - 1].first++;
		
		G [d1 - 1] [d2 - 1] = 1;   
		G [d2 - 1] [d1 - 1] = 1;
		cont++;
	}
	
	bool parada;
	
	{
		parada = true;
		for(int i = 0; i < p; i++){
			if( R [i].first < a){
				R[i].second = 0; 
				for(int j = 0; j < p; j++){
					G [i] [j] = 0;
				}
				for(int j = 0; j < p; j++){
					G [j] [i] = 0;
					if ( R [j].second == 1){
					R [j].first -1;
					}
				}
				parada = false;
			}
		}
	}while(!parada);
	
	cont = 0;
	
	for( int i= 0; i < p; i++){
		if ( R [i].second == 1){
			cout << i << " ";
			cont++;;
		}
	}
	
	if( cont == 0){
		cout << 0;
	}
	
	for (int i = 0; i < p; i++) {
        delete[] G[i];
    }
    delete[] G;
    
	return 0;
}
/*6 6 2
1 3
3 5
2 3
2 4
4 6
6 2*/
