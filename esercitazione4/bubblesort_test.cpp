#include <iostream>
#include <vector>
#include <cstdlib>
#include "funzioni_sort.hpp"
#include "randfiller.hpp"
#include <iostream>

int main(void) {
    randfiller rf;
    // creo vettori di dimensioni da 1 a 100 e testo il bubble sort
    for (int i=0; i<100; i++) {
        vector<int> vi;
        int size=rand() %100;
        vi.resize(size);
        rf.fill(vi, -100, 100);
        bubble_sort(vi);
        if (!is_sorted(vi)) {
            cout << "errore vettore di dimensione " << i << "\n";
            return EXIT_FAILURE;
        }

    }
    // testo il bubble sort su vettori di stringhe
    vector<string> v_string={"aurora","albero","politecnico","pasqua","vacanze","fogliame","zattera","sassolino","caffè","orto"};
    bubble_sort(v_string);
    for (int i = 0; i < 10; i++) {
        cout << v_string[i] << " ";
    }
    cout << "\n";
    if (!is_sorted(v_string)) {
        cout << "errore nel vettore di stringhe" << "\n";
        return EXIT_FAILURE;
        
    }
    
    cout << "Nessun problema nel bubblesort! :)" << "\n";
    
    return EXIT_SUCCESS;
    
    

}
