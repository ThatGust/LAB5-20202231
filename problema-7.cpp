#include <iostream>
#include <vector>
#include <stack>
#include <fstream>
#include <sstream>
using namespace std;

int V; // número de vértices
vector<vector<int>> adj; // listas de adyacencia
vector<bool> visitado;

// DFS iterativa
void dfsIter(int s) {
    stack<int> S;
    S.push(s);

    while (!S.empty()) {
        int v = S.top();
        S.pop();

        if (!visitado[v]) {
            cout << "Visitando: " << v << endl;
            visitado[v] = true;

            // Agregar vecinos a la pila
            // (para imitar la versión recursiva clásica, se puede recorrer en orden inverso)
            for (auto it = adj[v].rbegin(); it != adj[v].rend(); ++it) {
                int w = *it;
                if (!visitado[w])
                    S.push(w);
            }
        }
    }
}

// DFS principal (para grafos no conexos)
void GRAPHdfsIter() {
    for (int v = 0; v < V; ++v)
        if (!visitado[v])
            dfsIter(v);
}

// Cargar grafo desde archivo (listas de adyacencia)
void readGraph(const string &filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error al abrir el archivo.\n";
        exit(1);
    }

    file >> V;
    adj.assign(V, {});
    visitado.assign(V, false);

    string line;
    getline(file, line); // limpiar el buffer

    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        int v, w;
        ss >> v;
        while (ss >> w)
            adj[v].push_back(w);
    }

    file.close();
}

int main() {
    string filename;
    cout << "Ingrese el nombre del archivo del grafo: ";
    cin >> filename;

    readGraph(filename);
    GRAPHdfsIter();

    return 0;
}
