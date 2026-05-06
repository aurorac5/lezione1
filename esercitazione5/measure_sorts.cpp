#include "timecounter.h"
#include "randfiller.h"
#include "sorts.hpp"
#include <algorithm>
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>


int main(void) {
    timecounter tc;
    randfiller rf;

    for (int i=2; i<=8192 ; i=i*2) {
        vector<vector<int>> vec_vec(100,vector<int>(i));
        for(int j=0; j<100; j++) {
            rf.fill(vec_vec[j], -1000, 1000);
        }
       
        vector<vector<int>> v_bubble=vec_vec;
        vector<vector<int>> v_selection=vec_vec;
        vector<vector<int>> v_insertion=vec_vec;
        vector<vector<int>> v_sort=vec_vec;
        vector<vector<int>> v_merge=vec_vec;
        vector<vector<int>> v_quick=vec_vec;

        // calcolo la media per il bubble sort
        tc.tic();
        for (int k=0; k<100; k++) {
            bubble_sort(v_bubble[k]);   
        }
        double media_bubble=(tc.toc())/100;

        // calcolo la media per il selection sort
        tc.tic();
        for (int k=0; k<100; k++) {
            selection_sort(v_selection[k]);   
        }
        double media_selection=(tc.toc())/100;
        
        // calcolo la media per l'insertion sort
        tc.tic();
        for (int k=0; k<100; k++) {
            insertion_sort(v_insertion[k]);   
        }
        double media_insertion=(tc.toc())/100;

        // calcolo la media per il merge sort
        tc.tic();
        for (int k=0; k<100; k++) {
            mergesort(v_merge[k],0,i-1);   
        }
        double media_merge=(tc.toc())/100;

        // calcolo la media per il  quicksort
        tc.tic();
        for (int k=0; k<100; k++) {
            quicksort(v_quick[k],0,i-1);   
        }
        double media_quick=(tc.toc())/100;
        
        // calcolo la media per il sort
        tc.tic();
        for (int k=0; k<100; k++) {
            sort(v_sort[k].begin(),v_sort[k].end());   
        }
        double media_sort=(tc.toc())/100;
        
        cout<< "vettore di dimensione: "<< i << "\n" << "media bubble: " << media_bubble << "\n" << "media selection: " << media_selection << "\n" << "media insertion: " << media_insertion << "\n" << "media mergesort: " << media_merge<< "\n" << "media quicksort: "<<media_quick<< "\n"<<"media sort: " << media_sort << "\n" <<  "\n";


        

    }
    
return 0;
}