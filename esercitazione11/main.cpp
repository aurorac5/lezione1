#include <iostream>
#include <vector>
#include <Eigen/Dense>
#include "undirected_graph.hpp"
#include "lifo.hpp"
#include "graph_visit.hpp"
#include "DFS_DePina.hpp" 

using namespace std;

int main() {

    // Creo il grafo
    undirected_graph<int> G;

    G.add_edge(0, 1);
    G.add_edge(1, 2);
    G.add_edge(2, 3);
    G.add_edge(3, 4);
    G.add_edge(4, 5);
    G.add_edge(5, 0); 
    G.add_edge(0, 2); 
    G.add_edge(2, 5); 

    int num_nodi = G.all_nodes().size();
    int num_archi = G.all_edges().size();
    
    cout << "Numero di nodi nel grafo: " << num_nodi << endl;
    cout << "Numero di archi nel grafo: " << num_archi << endl;

    // Diamo dei pesi agli archi del grafo
    Eigen::MatrixXi pesi = Eigen::MatrixXi::Constant(num_nodi, num_nodi, INF);
    pesi(0, 1) = 18;  pesi(1, 0) = 18;
    pesi(1, 2) = 5;  pesi(2, 1) = 5;
    pesi(2, 3) = 6;  pesi(3, 2) = 6;
    pesi(3, 4) = 2;  pesi(4, 3) = 2;
    pesi(4, 5) = 9;  pesi(5, 4) = 9;
    pesi(5, 0) = 10; pesi(0, 5) = 10;
    pesi(0, 2) = 1;  pesi(2, 0) = 1;
    pesi(2, 5) = 12;  pesi(5, 2) = 12;

    //DFS CICLI 
    cout << "--- CICLI DFS ---" << endl;
    vector<vector<int>> cicli = cicli_dfs(G); 
    for (size_t i = 0; i < cicli.size(); i++) {  //stampo i nodi del ciclo
        cout << "Ciclo DFS " << i + 1 << ": ";
        for (size_t j = 0; j < cicli[i].size(); j++) {
            cout << cicli[i][j] << " ";
        }
        cout << endl;
    }

    //DE PINA
    cout << "\n--- CICLI DE PINA ---" << endl;
    vector<vector<bool>> cicli_pina= de_pina(G, pesi);
    for (size_t i = 0; i < cicli_pina.size(); i++) {
        cout << "Ciclo " << i+1<< ": \n";
        for (size_t j = 0; j < cicli_pina[i].size(); j++) {
            if (cicli_pina[i][j]) {
                cout << G.edge_at(j) << "\n";  //stampo gli archi del ciclo
            }
        }
        cout << endl;
    }

    return 0;
}