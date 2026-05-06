#include <iostream>
#include <vector>
#include <cstdlib>
#include "sorts.hpp"
#include "randfiller.h"

int main(void) {
    randfiller rf;
    // creo vettori di dimensioni da 1 a 100 e testo il quicksort
    for (int i=0; i<100; i++) {
        vector<int> vi;
        int size=rand() %100;
        vi.resize(size);
        rf.fill(vi, -100, 100);
        quicksort(vi,0,size-1);
        if (!is_sorted(vi)) {
            cout << "errore vettore di dimensione " << i << "\n";
            return EXIT_FAILURE;
        }

    }
    //// testo il quick sort su vettori di stringhe
    vector<string> v_string={"aurora","albero","politecnico","pasqua","vacanze","fogliame","zattera","sassolino","caffè","orto"};
    quicksort(v_string,0,9);
    for (int i = 0; i < 10; i++) {
        cout << v_string[i] << " ";
    }
    cout << "\n";
    if (!is_sorted(v_string)) {
        cout << "errore nel vettore di stringhe" << "\n";
        return EXIT_FAILURE;
    }
    cout << "Nessun problema nel quick sort! :)" << "\n";
    return EXIT_SUCCESS;
    

}
