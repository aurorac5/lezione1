#pragma once
using namespace std;
#include <numeric>
#include <concepts>
#include <iostream>
#include <algorithm>
#include <iostream>


template<typename I> requires integral<I>
class undirected_edge {
    I v1;
    I v2;
public: 
    // costruttore di default

    undirected_edge() : v1(0) , v2(0) {}
    // verifico il nodo minore nell'arco per ordinarli con from e to
    undirected_edge(const I& u, const I& v) {
        if (u<v) {
            v1=u;
            v2=v;
        }
        else {
            v1=v;
            v2=u;
        }    
    };
    // from-vertice minore
    I from() const { return v1; };
    // to-vertice maggiore
    I to() const { return v2; };


    //operatore per stabilire il minore tra due archi
    bool operator<(const undirected_edge<I>& other) const{
        // confronto prima i primi due nodi dei 2 archi
        if (v1 != other.v1) { 
            return v1<other.v1;
        }
        // se i primi due nodi sono uguali passo al confronto degli altri 2
        else {
            return v2<other.v2;
        };
    };

    // operatore per stabilire se 2 archi sono uguali
    bool operator==(const undirected_edge<I>& other) const{
        return (v1==other.v1) && (v2==other.v2);
    };

    };

// classe di stampa
template<typename I>

ostream& operator<<(ostream& os, const undirected_edge<I>& v)
{   
    os << v.from() << "-" << v.to() << "\n";
    return os;
};

