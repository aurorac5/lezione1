#pragma once
#include "lifo.hpp"
#include "fifo.hpp"
#include "undirected_graph.hpp"
using namespace std;


// graph_visit in base al tipo di contenitore che riceve in input (lifo/fifo), attua la bfs o dfs
template<typename I, typename Contenitore>
undirected_graph<I> graph_visit(const undirected_graph<I>& G, I nodo_sorgente, Contenitore& lista) {

    undirected_graph<I> albero;
    int n=G.all_nodes().size();
    // creo un vettore di booleani per ogni nodo per tracciare quelli visitati
    vector<bool> reached(n+1,false);
    // aggiungo alla coda o pila (in base al tipo di contenitore fifo o lifo) il nodo sorgente
    lista.put(nodo_sorgente);
    
    while (!lista.empty()) {
    // segno come raggiunto l'elemento che estraggo
       I u=lista.get();
       reached[u]=true;
       // cerco io suoi vicini, li aggiungo alla lista, li segno come raggiunti e creo un arco nell'albero
       for (const I& v: G.neighbours(u)) {
            if (!reached[v]) {
                lista.put(v);
                reached[v]=true;
                albero.add_edge(u,v);
            }

       }

    }
    return albero;
}

// funzione che attua la vera ricorsione dell'algoritmo;
// ne creo una separata altrimenti ogni volta che chiamo dfs_ricorsiva il vettore reached non mantiene le modifiche

template<typename I>
void ricorsione(const undirected_graph<I>& G, I u, vector<bool>& reached, undirected_graph<I>& albero) {
    for (const I& v: G.neighbours(u)) {
        if (!reached[v]) {
            reached[v]=true;
            albero.add_edge(u,v);

            ricorsione(G,v,reached,albero);
        }

    }

}


template<typename I>
undirected_graph<I> dfs_ricorsiva(const undirected_graph<I>& G, I nodo_sorgente) {
    undirected_graph<I> albero;
    int n=G.all_nodes().size();
    // creo un vettore di booleani che segni i nodi raggiunti
    vector<bool> reached(n+1,false);
    reached[nodo_sorgente]=true;
    ricorsione(G,nodo_sorgente,reached,albero);
    return albero;
   
}





