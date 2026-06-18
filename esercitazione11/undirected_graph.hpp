#pragma once
using namespace std;
#include <numeric>
#include <concepts>
#include <iostream>
#include <set>
#include <map>
#include <algorithm>
#include "undirected_edge.hpp"

template<typename I> requires integral<I>
class undirected_graph {
    set<undirected_edge<I>> archi;
    map<I, set<I>> lista_adiacenza;

public:
    // costruttore di default
    undirected_graph() {};

    // costruttore di copia
    undirected_graph(const undirected_graph& other) {
        archi=other.archi;
        lista_adiacenza=other.lista_adiacenza;
    }

    // metodo neighbours 
    set<I> neighbours(const I& nodo) const {
        if (lista_adiacenza.count(nodo)) {
            return lista_adiacenza.at(nodo);
        }
        else {
            return {};
        }

    }
    
    // metodo per aggiungere un arco
    void add_edge(const I& u, const I& v) {
        //inserisco il nuovo arco nel set di archi
        undirected_edge<I> nuovo_arco(u,v);
        archi.insert(nuovo_arco);
        // inserisco i 2 nodi l'uno nel set dell' altro
        lista_adiacenza[u].insert(v);
        lista_adiacenza[v].insert(u);

    }

    // metodo che restituisce gli archi
    set<undirected_edge<I>> all_edges() const {
        return archi;
    }

    // metodo che restituisce i modi
    set<I> all_nodes() const {
        set<I> nodi;
        for (auto&[nodo,vicini]: lista_adiacenza) {
            nodi.insert(nodo);
        }
        return nodi;
    }

    // metodo che restituisce dato un arco la sua numerazione all'interno del grafo
    int edge_number(const undirected_edge<I>& arco) const{
        int contatore=0;
        for (const auto& edge: archi) {
            if (edge==arco) {
                return contatore; //arco trovato restituisco la posizione
            }
            contatore=contatore+1;
        }
        return -1; //arco non trovato

    }

    //metodo che dato il numero dell'arco restituisce il rispettivo arco
    undirected_edge<I> edge_at(const I& posizione ) const{
        int contatore=0;
        for (const auto& edge: archi) {
            if (contatore==posizione) {
                return edge;
            }
            contatore=contatore+1;
        }
        return undirected_edge<I>(); //la posizione non è associata a nessun arco; restituisco un arco vuoto
    }

    

    //operatore che calcola la differenza tra 2 grafi
    undirected_graph<I> operator-(const undirected_graph<I>& other) const {
        undirected_graph<I> risultato; //inizializzo il grafo risultante
        set<I> nodi=all_nodes(); //trovo tutti i nodi di G

        for (const auto& u : nodi) { //itero su i nodi di G
            set<I> vicini=neighbours(u); // cerco i vicini di ogni nodo

            for (const auto& v : vicini) {
                undirected_edge<I> arco(u,v); // inizializzo un arco con ogni nodo e vicino (arco presente in G)

                if(other.edge_number(arco)==-1) { //verifico che tale arco non sia in G'
                    risultato.add_edge(u,v); // aggiungo l'arco al risultato
                }
            }
        }
        return risultato;
    

    }



};

