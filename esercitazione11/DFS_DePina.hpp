#pragma once
#include <set>
#include <limits>
#include <concepts>
#include "undirected_graph.hpp"
#include "undirected_edge.hpp"
#include <Eigen/Dense>
#include "graph_visit.hpp"
#include "dijkstra_new.hpp"
#include "lifo.hpp"

using namespace std;




template<typename I> 
bool findpath(const undirected_graph<I>& T, const I& u, const I& v, vector<I>& path, set<I>& visited) {
    visited.insert(u); // segno u come visitato
    path.push_back(u); // inserisco u nel cammino
    if (u==v) {
        return true;
    }
    for (const I& n: T.neighbours(u)) {  // cerco nei vicini di u 
        if (visited.count(n)==0) { //verifico che non siano stati visitati
            if (findpath(T,n,v,path,visited)) {  // verifico che il nodo vicino n mi porti a v tramite la chiamata ricorsiva
                return true; // esiste un cammino tra u e v
            }
        }
    }
    path.pop_back(); // non c'è un cammino tra u e v
    return false;

}

template<typename I> requires integral<I>
vector<vector<I>> cicli_dfs(const undirected_graph<I>& G) {
    vector<vector<I>> cicli;
    I nodo_sorgente=*G.all_nodes().begin();
    lifo<I> pila;
    undirected_graph<I> T=graph_visit(G,nodo_sorgente,pila);
    undirected_graph<I> C=G-T; // cerco il coalbero caratterizzato da archi che inseriti nell'albero formano dei cicli
    set<undirected_edge<I>> archi_C=C.all_edges();
    for (const auto& arco : archi_C) { // itero sugli archi di C (quelli che sicuramente formano un ciclo)
        I u=arco.from();
        I v=arco.to();
        set<I> visited;
        vector<I> path;
        if (findpath(T,u,v,path,visited)) { // entro se esiste un cammino tra i 2 nodi nell'albero
            path.push_back(u); // inserisce il nodo di partenza nel ciclo trovato
            cicli.push_back(path); // aggiungo il ciclo
        }

    }
    return cicli;
}

//prodotto scalare tra vettori booleani
bool prodotto_scalare(const vector<bool>& S, const vector<bool>& P) {
    
    int count=0;
    if (S.size()!=P.size()) {
        cerr << "Errore: vettori di dimensioni diverse" << endl;
        return false;
    }
    for (size_t i=0; i<S.size(); i++) { // verifico che ci sia 1 nella stessa posizione in entrambi i vettori
        if (S[i] && P[i]) {
            count++; // conto quante volte si verifica
        }
    }
    return (count%2)!=0; //restituisce true se il numero di 1 è dispari, 0 se è pari

    
    
}

//differenza simmetrica
vector<bool> differenza_simmetrica(const vector<bool>& S, const vector<bool>& P) {
    
    if (S.size()!=P.size()) {
        cerr << "Errore: vettori di dimensioni diverse" << endl;
    }
    vector<bool> risultato(S.size());
   
    for (size_t i=0; i<P.size(); i++) {
        risultato[i]= S[i] ^ P[i];
    } 

    
    return risultato;
}

template <typename I> 
vector<bool> ciclo_minimo(const undirected_graph<I>& G, vector<bool>& S_i, const Eigen::MatrixXi& pesi) {
    int N=G.all_nodes().size();
    set<undirected_edge<I>> archi_G=G.all_edges();
    int m=archi_G.size();

    
    const int INF = numeric_limits<int>::max();
    Eigen::MatrixXi pesi_G_primo = Eigen::MatrixXi::Constant(2*N, 2*N, INF);
    
    for (const auto& arco : archi_G) {
        int u = arco.from();
        int v = arco.to();
        int ind = G.edge_number(arco);

        

        int u_pos=u;
        int v_pos=v;
        int u_neg=u+N ;
        int v_neg= v+N;
        int peso_arco=pesi(u,v);
        if (ind !=-1){ 
            if (S_i[ind]) {
                pesi_G_primo(u_pos,v_neg)=peso_arco;
                pesi_G_primo(v_neg,u_pos)=peso_arco;
                pesi_G_primo(u_neg,v_pos)=peso_arco;
                pesi_G_primo(v_pos,u_neg)=peso_arco;
            }
            else {
                pesi_G_primo(u_pos,v_pos)=peso_arco;
                pesi_G_primo(v_neg,u_neg)=peso_arco;
                pesi_G_primo(u_neg,v_neg)=peso_arco;
                pesi_G_primo(v_pos,u_pos)=peso_arco;
            }
        }
    }
    int min_elementi=INF;
    vector<bool> C_i(m,false);
    for (int v=0; v<N; v++) {
       int sorgent_pos=v;
       int destinazione_neg=v+N;

       vector<int> distanze;
       vector<int> predecessori;
       dijkstra_new(2*N,pesi_G_primo,sorgent_pos,distanze,predecessori);
       if (distanze[destinazione_neg]!=INF) {
            int corrente=destinazione_neg;
            vector<bool> C_mu(m,false);
            bool cammino_valido=true;
            while (corrente!=sorgent_pos) {
                int pred=predecessori[corrente];
                if (pred == -1) {
                    cammino_valido=false;
                    break;
                }
                int u_orig=pred % N;
                int v_orig= corrente % N;
                
    
                undirected_edge<I> arco_corrente(u_orig,v_orig);
                int indice=G.edge_number(arco_corrente);
                if (indice!=-1 ) {
                    C_mu[indice]=!C_mu[indice];
                }
                corrente=pred;
            }

        
            if (cammino_valido ) {
                int conto=0;
                for (int k=0; k<m; k++) {
                    if (C_mu[k]) {
                        conto++;
                    }
                }
                if (conto<min_elementi) {
                    min_elementi=conto;
                    C_i=C_mu;
                }
            }
       }
    }
    return C_i;
}
template <typename I> 
vector<vector<bool>> de_pina(const undirected_graph<I>& G,const Eigen::MatrixXi& pesi ) {
    int E = G.all_edges().size();
    int V = G.all_nodes().size();
    I sorgente=*G.all_nodes().begin();
    lifo<I> pila;
    undirected_graph<I> T=graph_visit(G,sorgente,pila);
    
    undirected_graph<I> C=G-T;
    int k=C.all_edges().size();
    set<undirected_edge<I>> archi_coalbero=C.all_edges(); 

    // inizializzo le S
    vector<vector<bool>> S(k, vector<bool>(E,false));
    int i=0;
    for (const auto& e: archi_coalbero) {
        
        int indice=G.edge_number(e);
        if (indice != -1) {
            S[i][indice]=true;
            
        }
        i++;

    }
    
    vector<vector<bool>> B(k);

    for (int i=0; i<k; i++) {
        vector<bool> C_i=ciclo_minimo(G,S[i],pesi);

        B[i]=C_i;
        for (int j=i+1;j<k; j++) {
            if (prodotto_scalare(S[j],C_i)) {
                S[j]=differenza_simmetrica(S[j],S[i]);
            }
        }
    }
    return B;



}