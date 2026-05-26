#include <iostream>
#include <Eigen/Dense>
#include <Eigen/SVD>

const double gradiente_coniugato(const Eigen::MatrixXd& A, const Eigen::VectorXd& b, Eigen::VectorXd& x,const Eigen::VectorXd& x_ex, const double& res_tol) {
    Eigen::VectorXd res = b - A * x;
    Eigen::VectorXd p = res;
    unsigned int it = 0;

    while (res.norm() > res_tol)
  {
    const double alpha_k = ((p.transpose() * res) / (p.transpose() * A * p)).value();
   
    x = x + alpha_k * p;
    res = b - A * x;
    const double beta_k=((p.transpose()*A*res)/(p.transpose()* A *p)).value();
    p=res-beta_k*p;
    it++;
  }
  const auto err_rel = (x_ex.norm() == 0.0) ? (x - x_ex).norm() :
                                              (x - x_ex).norm() / x_ex.norm();

  std::cout.precision(4);
  std::cout<< std::scientific<< "Numero di iterazioni eseguite:"<< std::endl;
  std::cout<< std::scientific<< it<< std::endl;
  std::cout<< std::scientific<< "Errore relativo della soluzione:"<< std::endl;
  std::cout<< std::scientific<< err_rel<< std::endl;
 

  return err_rel;
}