#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

int V; // número de vértices
vector<vector<int>> adj; // lista de adyacencia
vector<bool> visited; // vértices visitados
int indent = 0; // nivel de sangría global

// Función auxiliar para imprimir sangría
void printIndent() {
    for (int i = 0; i < indent; i++)
        cout << "  "; // dos espacios por nivel
}

// DFS recursivo con rastreo
void dfsR(int v) {
    printIndent();
    cout << "Entrando a dfsR(" << v << ")\n";
    visited[v] = true;
    indent++;

    for (int w : adj[v]) {
        printIndent();
        cout << "Revisando arista (" << v << ", " << w << ")\n";
        if (!visited[w])
            dfsR(w);
    }

    indent--;
    printIndent();
    cout << "Saliendo de dfsR(" << v << ")\n";
}

// Función principal de DFS
void GRAPHdfs() {
    for (int v = 0; v < V; v++)
        if (!visited[v])
            dfsR(v);
}

// Leer grafo desde archivo
void readGraph(const string &filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error al abrir el archivo.\n";
        exit(1);
    }

    file >> V;
    adj.assign(V, {});
    visited.assign(V, false);

    string line;
    getline(file, line); // limpiar buffer

    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        int v;
        ss >> v;
        int w;
        while (ss >> w) {
            adj[v].push_back(w);
        }
    }

    file.close();
}

int main() {
    string filename;
    cout << "Ingrese el nombre del archivo de grafo: ";
    cin >> filename;

    readGraph(filename);
    GRAPHdfs();

    return 0;
}
