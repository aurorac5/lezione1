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
template<typename I>
void dijkstra(const undirected_graph<I>& G, const Eigen::MatrixXi&  pesi, I nodo_sorgente, vector<int>& distanze, vector<I>& predecessori) {

    int n=G.all_nodes().size();
    //inizializzo il vettore distanze dalla sorgente a infinito per ogni nodo
    distanze.assign(n,INF);
    //inizializzo il vettore predecessori a -1 per ogni nodo
    predecessori.assign(n,-1);

    predecessori[nodo_sorgente]=nodo_sorgente;
    distanze[nodo_sorgente]=0;

    // creo un set che rappresenti la mia coda con priorità (in odo che sia già odinata)
    set<pair<int,I>> priority_queue;

    for(int i=0;i<n;i++) {
        priority_queue.insert({distanze[i],i});
    }

    while (!priority_queue.empty()) {
        // estraggo il primo elemento dalla coda e lo elimino
        auto [p, u] = *priority_queue.begin(); 
        priority_queue.erase(priority_queue.begin());
        if (p == INF) break;

        for (const I& w: G.neighbours(u)) {
            
            int peso_uw=pesi(u,w);
            // controllo se la strada trovata fino ad adesso per w sia la  più vantaggiosa 
            if (distanze[u]+peso_uw < distanze[w]) {
                priority_queue.erase({distanze[w],w});
                // aggiorno il valore con il nuovo cammino più breve trovato
                distanze[w]= distanze[u]+peso_uw;
                predecessori[w]=u;
                // aggiorno la coda
                priority_queue.insert({distanze[w],w});
            }


        }
    }

}
