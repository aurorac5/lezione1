#include <optional>
#include <iostream>
#include <utility>
#include <algorithm>
#include <vector>
#include <cmath>
using namespace std;

template<typename T>
optional<vector<T>>
merge(vector<T>& vec, int p, int q, int r)
{   
    int n1=q-p+1;
    int n2=r-q;
    vector<T> L(n1+1);
    vector<T> R(n2+1);
    for (int i=0; i<n1; i++) {
        L[i]= vec[p+i];
    }
    for (int j=0; j<n2; j++) {
        R[j]=vec[q+j+1];
    }
    int i=0;
    int j=0;
    for (int k=p; k<=r; k++) {
        if (i < n1 && (j >= n2 || L[i] <= R[j]))
        {
            vec[k]=L[i];
            i=i+1;
        }
        else {
            vec[k]=R[j];
            j=j+1;
        }
    }
    return vec;

}

template<typename T>
int partition(vector<T>& vec, int p, int r) {
    T x=vec[r];
    int i=p-1;
    for ( int j=p; j<r; j++ ) {
        if (vec[j]<=x) {
            i=i+1;
            swap(vec[i],vec[j]);
        }
    }
    swap(vec[i+1],vec[r]);
    return i+1;
    
}




template<typename T>
optional<vector<T>>
mergesort(vector<T>& vec, int p, int r)
{
    if (vec.size()==0) {
        return{};
    }
    if ( p < r) {
        int q=floor((p+r)/2);
        mergesort(vec,p,q );
        mergesort(vec,q+1,r );
        merge(vec,p,q,r);

    }
    return vec;
}

template<typename T>
optional<vector<T>>
quicksort(vector<T>& vec, int p, int r)
{ 
    if (vec.size()==0) {
        return{};
    }
    if (p < r) {
        int q=partition(vec,p,r);
        quicksort(vec,p,q-1);
        quicksort(vec,q+1,r);

    }
    return vec;
}



template<typename T>
optional<vector<T>>
bubble_sort(vector<T>& vec)
{
    if (vec.size() == 0) {
        return {};
    }
    int n=vec.size();
    for (int i=0; i<= n-2; i++) {
        for (int j=n-1; j>i; j--) {
            if (vec[j]<vec[j-1]) {
                swap(vec[j],vec[j-1]);
            }
        }
    }
    return vec;
}


template<typename T>
optional<vector<T>>
selection_sort(vector<T>& vec)
{
    if (vec.size()==0) {
        return{};
    }
    int n=vec.size();
    for ( int i=0; i<=n-2; i++) {
        int min_index=i;
        for (int j=i+1; j<=n-1; j++) {
            if (vec[j]<vec[min_index]) {
                min_index=j;
            }
        }
        if (min_index!=i) {
            swap(vec[i],vec[min_index]);
        }


    }

    
    return vec;
}

template<typename T>
optional<vector<T>>
insertion_sort(vector<T>& vec)
{
    if (vec.size()==0) {
        return{};
    }
    int n=vec.size();
    for (int i=1; i<= n-1; i++) {
        T value=vec[i];
        int j=i-1;
        while (j>=0 && vec[j]>value) {
            swap(vec[j+1],vec[j]);
            j=j-1;
        }
        vec[j+1]=value;

    }
    return vec;
}
// in base ai risultati ottenuti creo una funzione che sotto la soglia stimata(circa 50) utilizzi 
//l'algorimo quadratico più veloce (insertion) e continui poi con il quicksort per dimensioni maggiori


//nuovo insertion che ordini solo parte del vettore da p a r
template<typename T>
optional<vector<T>>
insertion_new(vector<T>& vec, int p, int r)
{    if (vec.size()==0) {
        return{};
    }
    for ( int i=p+1; i<=r; i++) {
        T value=vec[i];
        int j=i-1;
        while (j>=p && vec[j]>value) {
            swap(vec[j+1],vec[j]);
            j=j-1;
        }
        vec[j+1]=value;
    
    }

}

template<typename T>
optional<vector<T>>
quick_insertion_sort(vector<T>& vec, int p, int r, int soglia = 50)
{
    if (vec.size()==0) {
        return {};
    }
    if (p < r)
    {
        if ((r-p+1) < soglia) {
            insertion_new(vec,p,r);
        } 
        else {
            int q = partition(vec, p, r);
            quick_insertion_sort(vec,p,q-1,soglia);
            quick_insertion_sort(vec,q+1,r,soglia);
        }
    }
    return vec;
}
template<typename T>

bool is_sorted(const vector<T>& vec) {
    if (vec.size()<=1) {
        return true;
    }
    else {
        int n=vec.size();
        for (int i=0; i<n-1; i++) {
            if (vec[i]>vec[i+1]) {
                return false;
            }
        }
        return true;
    }
}
