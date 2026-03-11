#include <fstream>
#include <iostream>
using namespace std;


int main(int argc, const char *argv[]) {
    
    string filename=argv[1];
    ifstream ifs(filename);
    if ( ifs.is_open() ) {
        cout << "File aperto correttamente" << "\n";
        while ( !ifs.eof() ) {
            
            string citta;
            double temp1;
            double temp2;
            double temp3;
            double temp4;
            ifs >> citta >> temp1 >> temp2 >> temp3 >> temp4;
            if ( ifs.fail() ) {
                cerr << "errore nel file\n";
                break;
            }
            double media=(temp1+temp2+temp3+temp4)/4;
            cout << citta << " " << media << "\n";
        }
    
    }
    else {
        cout << "Errore nell'apertura del file";

    }
    return 0;
}

   
