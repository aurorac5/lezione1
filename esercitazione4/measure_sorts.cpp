#include "time_counter.hpp"
#include "randfiller.hpp"
#include "funzioni_sort.hpp"
#include <algorithm>
#include <iostream>
#include <thread>
#include <chrono>

int main(void) {
    timecounter tc;
    randfiller rf;
    for (int i=4; i<= 8192; i=i*2) {
        vector<int> vi(i);
        rf.fill(vi, -100, 100);

        // calcolo il tempo per il bubble sort
        tc.tic();
        bubble_sort(vi);
        double secs_bubble=tc.toc();
        
        // calcolo il tempo per il selection sort
        tc.tic();
        selection_sort(vi);
        double secs_selection=tc.toc();
        
        // calcolo il tempo per l'insertion sort
        tc.tic();
        insertion_sort(vi);
        double secs_insertion=tc.toc();
       
        // calcolo il tempo per il sort
        tc.tic();
        sort(vi.begin(),vi.end());
        double secs_sort=tc.toc();
        cout<< "vettore di dimensione: "<< i << "\n" << "Tempo bubble: " << secs_bubble << "\n" << "Tempo selection: " << secs_selection << "\n" << "Tempo insertion: " << secs_insertion << "\n" << "Tempo sort: " << secs_sort << "\n" << "\n";


        

    }
    
return 0;
}