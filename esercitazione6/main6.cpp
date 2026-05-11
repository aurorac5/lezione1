#include "undirected_graph.hpp"
#include "undirected_edge.hpp"
#include <iostream>
using namespace std;

int main(void) {
    
    cout << "---TEST SUGLI OPERATORI DEGLI ARCHI---"<<"\n";
    undirected_edge<int> u(27,13); //creo un primo arco
    undirected_edge<int> v(7,13); //creo un secondo arco
    undirected_edge<int> w(7,13); // creo un terzo arco
    cout<< "arco 1: " << u << "\n"; // stampo il primo arco
    cout<< "arco 2: " << v << "\n"; // stampo il secondo arco
    cout<< "arco 3: " << w << "\n"; // stampo il secondo arco
    cout << " Il primo arco è minore del secondo? " << "\n";
    if (u<v) {
        cout << "Si" << "\n";
    }
    else { 
        cout<< "No" << "\n";
    }

    cout << " Il secondo arco è minore del primo? " <<  "\n";
    if (v<u) {
        cout << "Si" << "\n";
    }
    else { 
        cout<< "No" << "\n";
    }

    cout << " Il secondo arco è uguale al terzo? " <<  "\n";
    if (w==v) {
        cout << "Si" << "\n";
    }
    else { 
        cout<< "No" << "\n";
    }



    cout << "---TEST SUI GRAFI---"<<"\n";
    // creo e stampo il primo grafo
    undirected_graph<int> grafo1;
    grafo1.add_edge(1,8);
    grafo1.add_edge(5,3);
    grafo1.add_edge(7,2);
    grafo1.add_edge(4,4);
    grafo1.add_edge(4,3);
    grafo1.add_edge(7,8);
    grafo1.add_edge(7,6);

    cout<< "-GRAFO 1:" << "\n";

    // stampo i nodi del primo grafo
    cout << "Nodi grafo 1: " << "\n";
    for (const auto& nodo: grafo1.all_nodes()) {
        cout << nodo << "\n";
 
    }

    // stampo gli archi del primo grafo
    cout<< "Archi grafo 1:" <<"\n";
    for (const auto& arco: grafo1.all_edges()) {
        cout << arco << "\n";
 
    }
    cout<< "-GRAFO 2:" << "\n";
    // creo e stampo il secondo grafo
    undirected_graph<int> grafo2;
    grafo2.add_edge(1,2);
    grafo2.add_edge(5,5);
    grafo2.add_edge(4,5);
    grafo2.add_edge(6,7);
    grafo2.add_edge(4,3);
    grafo2.add_edge(7,8);

    // stampo i nodi del secondo grafo
    cout << "Nodi grafo 2: " << "\n";
    for (const auto& nodo: grafo2.all_nodes()) {
        cout << nodo << "\n";
 
    }

    // stampo gli archi del secondo grafo
    cout<< "Archi grafo 2:" <<"\n";
    for (const auto& arco: grafo2.all_edges()) {
        cout << arco << "\n";
 
    }

    // verifico il metodo dei vicini con un nodo del primo grafo
    set<int> vicini_nodo5=grafo1.neighbours(5);
    cout << "i vicini del nodo 5 del primo grafo sono: "<< "\n";
    for (int i: vicini_nodo5) {
        cout<< i << "\n";
    }

    // verifico il metodo edge_number con un arco del secondo grafo
    int posizione_arco=grafo2.edge_number(undirected_edge<int>(4,3));
    cout<< "La posizione dell'arco [4,3] è " << posizione_arco << "\n";

    // verifico il metodo edge_at
    undirected_edge<int> arco1=grafo1.edge_at(3); // cerco l'arco in posizione 3
    undirected_edge<int> arco2=grafo2.edge_at(10); // cerco un arco in posizione 10 (non esiste)
    cout<< "L'arco in posizione 3 è " << arco1 << "\n";
    cout<< "L'arco in posizione 10 è " << arco2 << "\n";

    // verifico l'operafore di differenza tra i grafi e stampo il risultato
    undirected_graph<int> grafo_differenza=grafo1-grafo2;

    // stampo gli archi del grafo differenza
    cout<< "Grafo differenza (grafo1-grafo2):" <<"\n";
    for (const auto& arco: grafo_differenza.all_edges()) {
        cout << arco << "\n";
 
    }




    
    


    
}