#include <iostream>
#include <vector>
#include <queue>
using namespace std;

typedef pair <int,int> ii;
typedef vector <int> vi;
typedef vector <ii> vii;

vector <vi>  grafo;
queue <int> fila;
vi grauDeEntrada;


void Khan (int vertices){
    for(int i= 0; i < vertices; i++){
        if(grauDeEntrada[i] == 0){
            fila.push(i);
        }
    }
	
	queue <int> resposta; 
	  
    for(int i= 0; i < vertices; i++){
        if(fila.empty()){
			cout<< -1 << endl;
			return;
		}
        int prox;
        prox = fila.front();
        fila.pop();
		
		     
		resposta.push(prox);
		
        for ( int j= 0; j < grafo[prox].size(); j++){
            int v;
            v = grafo[prox][j];
            grauDeEntrada[v]--;
            if (grauDeEntrada[v] == 0){
                fila.push(v);
            }
        } 


    }
	for (int i= 0; i < vertices ; i++){
		if(i+1 == vertices){
			cout << resposta.front();
		}else{
		cout << resposta.front() <<" ";
		}
		resposta.pop();
	}
	cout << endl;
}

int main (){

    int v, a;

    cin >> v >> a;

    while( v != 0 and a!= 0){       

        grafo.assign(v,vi());
        grauDeEntrada.assign(v,0);

        int m,n;

        for(int i= 0; i < a; i++){
            cin >> m >> n;

            grafo[m].push_back(n);
            grauDeEntrada[n]++;
						
        }
		
		int cont= 0; 
		
		for(int i= 0; i<v; i++){
			if(grauDeEntrada[i] == 0){
				cont ++;
			}
		}
		
		if(cont != 0){
        Khan(v);
        }else{
        cout << -1 << endl;
		}
		
        grafo.clear();

        cin >> v >> a;
    }

    return 0;
}
