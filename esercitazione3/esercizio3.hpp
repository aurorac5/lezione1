using namespace std;
#include <numeric>
#include <concepts>
#include <iostream>


// classe razionali
template<typename I> requires integral<I>
class rational {
    I num_;
    I den_;

   
public:
    
    // NaN se num e den sono nulli
    bool NaN() const { return den_==0 && num_==0;} 
    // inf se solo il denominatore è nullo

    bool inf() const { return den_==0 && num_!=0;} 

    // per reppresentare la frazione semplificata
    void semplifica() {
       if (den_==0 ) return;
       I mcd = gcd(num_,den_);
       num_/= mcd;
       den_/= mcd;
    }
    // costruttore di default
    rational()
       : num_(I{0}), den_(I{1})
    {}
    // costruttore user-defined (semplificato)
    rational(const I& pn, const I& pd)
        : num_(pn), den_(pd) {
        if (den_!=0) {
            semplifica();
        }
    }
    

    I num() const { return num_; }
    I den() const { return den_; }

    // implementazione canonica della somma

    rational& operator+=(const rational& other) {


        // somma con NaN restituisce NaN
        if (this->NaN() || other.NaN()) {
        num_ = 0;
        den_ = 0; 
        return *this;
		}
		
        // somma con inf restituisce inf
		if (this->inf() || other.inf()) { 
        num_ = 1;
        den_ = 0;
        return *this;
		}
		
        num_ = num_ * other.den_ + den_ * other.num_;
        den_ = den_ * other.den_;
        semplifica();
        return *this;
    }
    
    rational operator+(const rational& other) const {
        rational ret = *this;
        ret += other;
        return ret;
    }

    //  implementazione canonica sottrazione
    rational& operator-=(const rational& other) {
        
        // sottrazione un NaN restituisce NaN
        if (this->NaN() || other.NaN()) {
        num_ = 0;
        den_ = 0;
        return *this;
		}
		
        // sottrazione con un inf restituisce inf
		if (this->inf() || other.inf()) {
        num_ = 1;
        den_ = 0;
        return *this;
		}

        num_ = num_ * other.den_ - den_ * other.num_;
        den_ = den_ * other.den_;
        semplifica();
        return *this;
    }

    rational operator-(const rational& other) const {
        rational ret = *this;
        ret -= other;
        return ret;
    }

    // implementazione canonica moltiplicazione
    rational& operator*=(const rational& other) {

        // moltiplicazione con un NaN restituisce NaN
        if (this->NaN() || other.NaN()) { 
        num_ = 0;
        den_ = 0;
        return *this;
		}
		
        //moltiplicazione con un inf restituisce inf
		if (this->inf() || other.inf()) {
        num_ = 1;
        den_ = 0;
        return *this;
		}
		
        num_ = num_ * other.num_;
        den_ = den_ * other.den_;
        semplifica();
        return *this;
    }

    rational operator*(const rational& other) const {
        rational ret = *this;
        ret *= other;
        return ret;
    }

    // implementazione canonica divisione
    rational& operator/=(const rational& other) {

        // divisione con un NaN restituisce NaN
        if (this->NaN() || other.NaN()) {
        num_ = 0;
        den_ = 0;
        return *this;
		}
		
        // se divido per zero restituisce infinito
		if (other.num_ == 0 && other.den_ != 0) {
        num_ = 1; 
        den_ = 0;
        return *this;
		}
        
        num_ = num_ * other.den_;
        den_ = den_ * other.num_;
        semplifica();
        return *this;
    }

    rational operator/(const rational& other) const {
        rational ret = *this;
        ret /= other;
        return ret;
    }
    
    };
    

// classe di stampa
template<typename T>
std::ostream&
operator<<(std::ostream& os, const rational<T>& r)
{   if (r.NaN()) os << "NaN";
    else if (r.inf()) os << "Inf";  
    else os << "(" << r.num() << "/" << r.den() << ")";
    return os;
}


    
    
    
    
