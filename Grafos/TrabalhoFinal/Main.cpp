#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <utility>
#include <queue>
#include <algorithm>
#include <chrono>
#include <math.h>
#include <cfloat>

struct resposta {
	double distancia;
	double maior_aresta;

	resposta() {
		distancia = 0;
		maior_aresta = -1;
	}
};

using namespace std;

typedef pair <double, double>* pares;

double calcula_maior_aresta(double** matriz, vector<int> rota) {

	double maior_aresta = -1;
	int n = rota.size();
	for (int i = 1; i < n; i++) {
		if (matriz[rota[i - 1]][rota[i]] > maior_aresta) {
			maior_aresta = matriz[rota[i - 1]][rota[i]];
		}
	}
	return maior_aresta;
}

vector<int> OPT(double** matriz, vector<int> rota, int tamanho) {
	
	bool melhorou = true;
	double valor_antigo, valor_novo;
	valor_antigo = calcula_maior_aresta(matriz, rota);

	while (melhorou) {

		melhorou = false;

		for (int i = 1; i < tamanho - 1; i++) {
			for (int j = i + 1;j < tamanho; j++) {
				vector<int> nova_rota = rota;
				reverse(nova_rota.begin() + i, nova_rota.begin() + j + 1);
				valor_novo = calcula_maior_aresta(matriz, nova_rota);

				if (valor_novo < valor_antigo) {
					rota = nova_rota;
					valor_antigo = valor_novo;
					melhorou = true;
				}
			}
		}
	}
	cout << "Apos aplicao algoritmo a maior aresta foi com o valor : " << valor_antigo << endl;
	cout << "A rota final encontrada foi: "; 
	for (int i : rota) {
		cout << "v_"<< i << " ";
	}
	cout << endl;
		
		ofstream arquivo_saida("rota_final.txt"); // Cria um arquivo para salvar a rota
		
		if (arquivo_saida.is_open()) {
		arquivo_saida << "Rota final encontrada:\n";
		for (int i : rota) {
			arquivo_saida << "v_" << i << " ";
		}
			arquivo_saida << endl;
			arquivo_saida.close();
			cout << "A rota foi salva no arquivo 'rota_final.txt'." << endl;
		} else {
		cerr << "Erro ao criar o arquivo para salvar a rota." << endl;
	}
	
	return rota;
}

double pitagoras(const double &x1, const double& x2, const double& y1, const double& y2) {

	double x = x2 - x1;
	double y = y1 - y2;
	double hip = x * x + y * y;
	return sqrt(hip);
}

void calcula_distancias(const pares &cord, double** &matriz, const int &n_vertices) {
	// preenche a matriz de adjacencia com o peso dos vertices;
	for (int i = 0; i < n_vertices; i++) {
		for (int j = 0; j < n_vertices; j++) {
			if (i == j) {
				matriz[i][j] = 0;
			}
			else {
				matriz[i][j] = pitagoras(cord[i].first,cord[j].first,cord[i].second,cord[j].second);
			}
		}
	}
}

void imprimi(double**& matriz) {
	for (int i = 0; i < 5;i++) {
		for (int j = 0; j < 5; j++) {
			cout << matriz[i][j] << " ";
		}
		cout << endl;
	}
}

resposta insercao(double**& matriz,const int& origem, int tamanho) {

	vector<bool> visitado(tamanho, false);
	vector<int> rota;
	resposta resultado;

	visitado[origem] = true;
	rota.push_back(origem);

	double maior_dist = -1;
	int maior;

	for (int i = 0; i < tamanho; i++) {
		if (matriz[origem][i] > maior_dist) {
			maior_dist = matriz[origem][i];
			maior = i;
		}
	}

	
	double distancia = maior_dist * 2; //Ida e volta   0 - 1 - 0
	visitado[maior] = true;
	rota.push_back(maior);
	rota.push_back(origem);

	double menor_dist;
	int proximo_no;

	while (rota.size() < tamanho + 1) {
		for (int i = 0; i < tamanho; i++) {

			//Encontra o no com a maior menor distancia dos nos da rota 
			if (!visitado[i]) {
				menor_dist = DBL_MAX;
				maior_dist = -1;
				for (int j = 0; j < rota.size(); j++) {
					if (matriz[i][rota[j]] < menor_dist) {
						menor_dist = matriz[i][rota[j]];
					}
				}
				if (maior_dist < menor_dist) {
					maior_dist = menor_dist;
					proximo_no = i;
				}
			}
		}


		//Verifica o local de menor impacto para adicionar o novo no

		double menor_impacto = DBL_MAX;
		int primeiro_no;

		for (int k = 0; k < rota.size() - 1; k++) {
			int l = k + 1;

			double impacto = matriz[rota[k]][proximo_no] + matriz[proximo_no][rota[l]] - matriz[rota[k]][rota[l]];
			if (menor_impacto > impacto) {
				primeiro_no = k;
				menor_impacto = impacto;
			}
		}
		rota.insert(rota.begin() + primeiro_no + 1, proximo_no);
		resultado.distancia += menor_impacto;
		visitado[proximo_no] = true;
	}

	// Procura a maior aresta na rota definida

	resultado.maior_aresta = calcula_maior_aresta(matriz, rota);

	OPT(matriz, rota,tamanho);
	
	return resultado;
}

int main() {
	
	auto start = chrono::high_resolution_clock::now();
		
	bool deArquivo;
    cout << "Deseja ler os dados de um arquivo? (1 - Sim, 0 - Nao): ";
    cin >> deArquivo;
	int n_vertices;
	
	if (deArquivo) {
		/*string endereco_de_arquivo;
		cout<< " Insira o enderco de arquivo que deseja ler: ";
		cin >> endereco_de_arquivo;
		ifstream arquivo(endereco_de_arquivo);*/
		
		ifstream arquivo("C:\\Users\\arthu\\OneDrive\\Área de Trabalho\\texto.txt");
		string info;
		
		
		if (!arquivo.is_open()) {
				cerr << "Erro ao abrir o arquivo." << endl;
			return 1;
		}
		
		getline(arquivo, info);
		arquivo >> info;
		arquivo >> info;
		arquivo >> n_vertices;

		arquivo.ignore();
		getline(arquivo, info);
		arquivo.ignore();
		getline(arquivo, info);
		
		pares cord = new pair<double, double>[n_vertices]; // cria um vetor com as coordenadas dos pontos;
	    double** matriz = new double* [n_vertices];
		
		int lixo;
		
		for (int i = 0; i < n_vertices; i++) {
			matriz[i] = new double[n_vertices];
			arquivo >> lixo;
			arquivo >> cord[i].first >> cord[i].second; // preenche o vetor com as cordenadas dos pontos
		
		} // aloca a matriz dinamicamente
	
		calcula_distancias(cord, matriz, n_vertices);	
		delete[] cord;
		resposta resultado = insercao(matriz, 0, n_vertices);	
	
	} else { 
		string tipoStr;
        cout << "Digite o tipo de coordenada (GEO ou EUC_2D): ";
        cin >> tipoStr;
            
        cout << "Digite o numero de vertices: ";
        cin >> n_vertices;
        
        pares cord = new pair<double, double>[n_vertices]; // cria um vetor com as coordenadas dos pontos;
		double** matriz = new double* [n_vertices];
        
        cout << "Digite as coordenadas (x y) de cada vértice:" << endl;
        for (int i = 0; i < n_vertices; i++) {
			matriz[i] = new double[n_vertices];
			cin >> cord[i].first >> cord[i].second; // preenche o vetor com as cordenadas dos pontos
		} // aloca a matriz dinamicamente
		
		calcula_distancias(cord, matriz, n_vertices);	
		delete[] cord;
		resposta resultado = insercao(matriz, 0, n_vertices);	
	} 
	
	auto end = chrono::high_resolution_clock::now();
	auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
	cout << "O codigo demorou " << duration.count() << " ms para rodar." << endl;
	
	return 0;
}

