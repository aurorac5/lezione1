#pragma once
#include <set>
#include <map>
#include <limits>
#include "undirected_graph.hpp"
#include "undirected_edge.hpp"
#include <Eigen/Dense>
using namespace std;
// do in input a dijkstra il grafo, la matrice dei pesi, il nodo sorgente, i vettori (che poi svuoto) distanze e predecessori che riempio nel processo
const int INF = numeric_limits<int>::max();
template<typename T>
void dijkstra_new(int n_nodi, const Eigen::MatrixXi&  pesi, T nodo_sorgente, vector<int>& distanze, vector<T>& predecessori) {

    //inizializzo il vettore distanze dalla sorgente a infinito per ogni nodo
    distanze.assign(n_nodi,INF);
    //inizializzo il vettore predecessori a -1 per ogni nodo
    predecessori.assign(n_nodi,-1);

    predecessori[nodo_sorgente]=nodo_sorgente;
    distanze[nodo_sorgente]=0;

    // creo un set che rappresenti la mia coda con priorità (in odo che sia già odinata)
    set<pair<int,T>> priority_queue;

    for(int i=0;i<n_nodi;i++) {
        priority_queue.insert({distanze[i],i});
    }

    while (!priority_queue.empty()) {
        // estraggo il primo elemento dalla coda e lo elimino
        auto [p, u] = *priority_queue.begin(); 
        priority_queue.erase(priority_queue.begin());

        if (p == INF) break;

        for (int v=0; v<n_nodi; v++) {            
            int peso_uv=pesi(u,v);
            if (peso_uv!=INF){
                if (distanze[u]+peso_uv< distanze[v]) {
                    priority_queue.erase({distanze[v],v});
                    distanze[v]= distanze[u]+peso_uv;
                    predecessori[v]=u;
                    priority_queue.insert({distanze[v],v});
                }
            }
        }
    }

}

