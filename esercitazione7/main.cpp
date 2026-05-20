#include <iostream>
#include <vector>
#include <Eigen/Dense>
#include <optional>
#include "undirected_graph.hpp"
#include "undirected_edge.hpp"
#include "Dijkstra.hpp"
#include "fifo.hpp"
#include "lifo.hpp"
#include "graph_visit.hpp"

int main(void) {
    undirected_graph<int> G;
    G.add_edge(1,8);
    G.add_edge(5,3);
    G.add_edge(7,2);
    G.add_edge(1,4);
    G.add_edge(4,3);
    G.add_edge(7,8);
    G.add_edge(7,6);
    G.add_edge(4,7);
    G.add_edge(2,5);
    G.add_edge(5,8);
    // test BFS e DFS
    lifo<int> s;
    auto dfsG=graph_visit(G, 1,s);
    cout<< "Albero dfs 1:" <<"\n";
    for (const auto& arco: dfsG.all_edges()) {
        cout << arco << "\n";
 
    }

    fifo<int> q;
    auto bfsG=graph_visit(G, 1,q);
    cout<< "Albero bfs:" <<"\n";
    for (const auto& arco: bfsG.all_edges()) {
        cout << arco << "\n";
 
    }

    auto albero_dfs_ricorsiva=dfs_ricorsiva(G,1);
    cout<< "Albero dfs ricorsiva:" <<"\n";
    for (const auto& arco: albero_dfs_ricorsiva.all_edges()) {
        cout << arco << "\n";
 
    }
    // test Dijkstra (creo una matrice di pesi in modo tale che il grafo resti undirected)
    Eigen::MatrixXi pesi = Eigen::MatrixXi::Zero(9, 9);
    pesi(1, 8) = 4;  pesi(8, 1) = 4;
    pesi(5, 3) = 2;  pesi(3, 5) = 2;
    pesi(7, 2) = 6;  pesi(2, 7) = 6;
    pesi(1, 4) = 1;  pesi(4, 1) = 1;
    pesi(4, 3) = 3;  pesi(3, 4) = 3;
    pesi(7, 8) = 2;  pesi(8, 7) = 2;
    pesi(7, 6) = 5;  pesi(6, 7) = 5;
    pesi(4, 7) = 9;  pesi(7, 4) = 9;
    pesi(2, 5) = 13;  pesi(5, 2) = 13;
    pesi(5, 8) = 4;  pesi(8, 5) = 4;

    vector<int> distanze;
    vector<int> predecessori;
    dijkstra(G, pesi, 1, distanze, predecessori);

    for (int i = 1; i < 9; ++i) {
        cout << "Nodo " << i << " Distanza minima da 1: "<< distanze[i]<< " predecessore: " << predecessori[i]<< "\n";
      
    }






}

