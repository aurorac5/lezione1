#include <iostream>
#include <vector>
#include <cstdlib>
#include "funzioni_sort.hpp"
#include "randfiller.hpp"

int main(void) {
    randfiller rf;
    // creo vettori di dimensioni da 1 a 100 e testo il selection sort
    for (int i=0; i<100; i++) {
        vector<int> vi;
        int size=rand() %100;
        vi.resize(size);
        rf.fill(vi, -100, 100);
        selection_sort(vi);
        if (!is_sorted(vi)) {
            cout << "errore vettore di dimensione " << i << "\n";
            return EXIT_FAILURE;
        }

    }
    //// testo il selection sort su vettori di stringhe
    vector<string> v_string={"aurora","albero","politecnico","pasqua","vacanze","fogliame","zattera","sassolino","caffè","orto"};
    selection_sort(v_string);
    for (int i = 0; i < 10; i++) {
        cout << v_string[i] << " ";
    }
    cout << "\n";
    if (!is_sorted(v_string)) {
        cout << "errore nel vettore di stringhe" << "\n";
        return EXIT_FAILURE;
    }
    cout << "Nessun problema nel selection sort! :)" << "\n";
    return EXIT_SUCCESS;
    

}
