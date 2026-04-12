#include "time_counter.hpp"
#include "randfiller.hpp"
#include "funzioni_sort.hpp"
#include <algorithm>
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>


int main(void) {
    timecounter tc;
    randfiller rf;
    for (int i=4; i<= 8192; i=i*2) {
        vector<int> vi(i);
        rf.fill(vi, -100, 100);
        // correzione dell'errore: creo copie del vettore vi in modo da ordinare lo stesso vettore di partenza
        vector<int> v_bubble=vi;
        vector<int> v_selection=vi;
        vector<int> v_insertion=vi;
        vector<int> v_sort=vi;

        // calcolo il tempo per il bubble sort
        tc.tic();
        bubble_sort(v_bubble);
        double secs_bubble=tc.toc();
        
        // calcolo il tempo per il selection sort
        tc.tic();
        selection_sort(v_selection);
        double secs_selection=tc.toc();
        
        // calcolo il tempo per l'insertion sort
        tc.tic();
        insertion_sort(v_insertion);
        double secs_insertion=tc.toc();
       
        // calcolo il tempo per il sort
        tc.tic();
        sort(v_sort.begin(),v_sort.end());
        double secs_sort=tc.toc();
        cout<< "vettore di dimensione: "<< i << "\n" << "Tempo bubble: " << secs_bubble << "\n" << "Tempo selection: " << secs_selection << "\n" << "Tempo insertion: " << secs_insertion << "\n" << "Tempo sort: " << secs_sort << "\n" << "\n";


        

    }
    
return 0;
}