#include <iostream> 
#include <vector>
#include <queue>
using namespace std;

typedef pair<int,int> ii;
typedef vector<int> vi;
typedef vector<ii> vii;

vector <vii> LA;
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

int djikstra(int u){
	
}

int main (){

	int v, a, c, i;
	cin>>v>>a>>c;

	for(i= 0; i<v; i++){
		vii lista;
		LA.push_back(lista);
	}

	int inicio, final;
	cin>>inicio>>final;

	for(i= 0; i<a; i++){
		int n, m, p;
		
		LA[n].push_back({m,p});
	}
	

	return 0;
}


