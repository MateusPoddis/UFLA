#include <iostream>
#include <vector>
#include <queue>
using namespace std;

typedef  pair<int,int> ii;
typedef vector<int> vi;
typedef vector<ii> vii;

vector<vii> LA;
vi explorado;
priority_queue <ii> Q;

void atualizar_fila(int u){
		explorado[u] = 1;
		
		for( int j= 0; j< LA[u].size(); j++){
			
			ii v= LA [u][j];
			if(!explorado[v.first]){
					Q.push(ii(-v.second, -v.first));
			}	
		}
}

int prim(int n){
	explorado.assign(n,0);
	atualizar_fila(0);
	
	int custo = 0;
	
	while (!Q.empty()){
			ii u = Q.top();
			Q.pop();
			
			int w= -u.first;
			int v= -u.second;
			
			if(!explorado[v]){
				custo+= w;
				atualizar_fila(v);
			}
	}
	return custo;
}

int main () {
	
	int v, a, i;
	
	cin>> v >> a;
	
	while( v!=0 and a!= 0){
		
		LA.clear();
		
		for( i= 0; i < v; i++){
			vii lista;
			LA.push_back(lista);
		}
		
		int m, n, p,soma= 0, resultado= 0;
		
		for( i= 0; i < a; i++){
			cin>>m>>n>>p;
			soma+= p;
			
			LA[m].push_back({n,p});
			LA[n].push_back({m,p});		
		}
		resultado=  soma- prim(v);
		cout<< resultado<<endl;
		cin>>v>>a;
	}
			
	return 0;
}


