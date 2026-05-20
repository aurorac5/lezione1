#pragma once
using namespace std;
#include <numeric>
#include <concepts>
#include <iostream>
#include <algorithm>
#include <iostream>
#include <list>
template<typename T> 

class fifo{
    list<T> coda;
public:
    // costruttore di default
    fifo() {};
    // metodo put
    void put(const T& elemento) {
       coda.push_back(elemento);
    }
    // metodo put
    T get() {
        T x=coda.front();
        coda.pop_front();
        return x;

    }
    // metodo empty
    bool empty() const {
        if (coda.size()==0) {
            return 1;
        }
        return 0;
    }
};