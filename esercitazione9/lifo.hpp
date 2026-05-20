#pragma once
using namespace std;
#include <numeric>
#include <concepts>
#include <iostream>
#include <algorithm>
#include <iostream>
#include <list>

template<typename T> 
class lifo{
    list<T> pila;
public:
    // costruttore di default
    lifo() {};
    // metodo put
    void put(const T& elemento) {
       pila.push_front(elemento);
    }
    // metodo put
    T get()  {
        T x=pila.front();
        pila.pop_front();
        return x;

    }
    // metodo empty
    bool empty() const {
        if (pila.size()==0) {
            return 1;
        }
        return 0;
    }
};