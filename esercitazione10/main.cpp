#include <iostream>
#include <Eigen/Dense>
#include <Eigen/SVD>
#include <cstdlib>
#include "gradiente_coniugato.hpp"
double condA(const Eigen::MatrixXd& A)
{
  Eigen::JacobiSVD<Eigen::MatrixXd> svd(A);
  Eigen::VectorXd singularValuesA = svd.singularValues();
  return singularValuesA.maxCoeff() / singularValuesA.minCoeff();
}

int main(void) 
{
  const double tol = 1.0e-15;
  for (unsigned int n = 4; n<=128 ; n=n*2) {

    Eigen::MatrixXd B = Eigen::MatrixXd::Random(n, n);
    

    if (abs(B.determinant()) < tol){
      return -1;
    }
    // creo A matrice simmetrica definita positiva
    Eigen::MatrixXd A = B.transpose() * B;
    // creo il vettore soluzione esatta
    Eigen::VectorXd x_ex = Eigen::VectorXd::Ones(n);
    // creo il vettore termine noto
    Eigen::VectorXd b = A * x_ex;
    // vettore di partenza x0
    Eigen::VectorXd x = Eigen::VectorXd::Zero(n);

    std::cout.precision(2);
    std::cout<< "Dimensione del sistema:"<< n << std::endl;
    std::cout<< std::scientific<< "Condizionamento della matrice: "<< condA(A)<< std::endl;


    const double res_tol = 1.0e-10;


    const double err_relativo=gradiente_coniugato(A,b,x,x_ex,res_tol);


    // eseguo un test per verificare la convergenza del metodo
    if (err_relativo>1.0e-10) {
      std::cout<<"TEST FALLITO ALLA DIMENSIONE: " << n << std::endl;
      return EXIT_FAILURE;
    }
    std::cout<< "TEST SUPERATO" << "\n" << std::endl;

  }
  return EXIT_SUCCESS;

}
