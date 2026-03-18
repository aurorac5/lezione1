#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    static int const N=10;
    double arr[N]={5.3,7.2,8.9,4.0,6.7,3.2,5.5,9.9,0.2,6.1};
    double minimo=arr[0];
    double massimo=arr[0];
    double somma=arr[0];
    
    for (int i=1; i<=N-1; i=i+1) {
        minimo=min(arr[i],minimo);
        massimo=max(arr[i],massimo);
        somma=somma+arr[i];
    }
    double media=somma/N;
    double somma2=(arr[0]-media)*(arr[0]-media);
    for (int i=1; i<=N-1; i=i+1) {
        somma2=somma2+(arr[i]-media)*(arr[i]-media);
    }
    double deviazione=sqrt(somma2/(N-1));
    cout << "Il minimo è " << minimo << "\n";
    cout << "Il massimo è " << massimo << "\n";
    cout << "La media è " << media << "\n";
    cout << "La deviazione standard è " << deviazione << "\n";

    //algoritmo bubblesort
    int contatore=1;
    while (contatore>=1) {
        contatore=0;

        for (int i=0; i<=N-1; i=i+1) {
            if (arr[i]>arr[i+1]) {
 
            double a=arr[i];
            double b=arr[i+1];
            arr[i]=b;
            arr[i+1]=a;

            contatore=contatore+1;
            }

        }

    }

 

    for (int i=0; i<=N-1; i=i+1) {
        cout << arr[i] << " ";
    }

    return 0;

}
    

