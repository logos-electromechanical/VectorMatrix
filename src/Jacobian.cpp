#include "Jacobian.h"
#include <cmath>

// Based on https://www.youtube.com/watch?v=wrQA1_nei7w
template<typename T, int n, int m, int p = 2>
BLA::Matrix<n,1,T> Jacobian::roots(BLA::Matrix<n,1,T> &guess, const BLA::Matrix<m,n,T> &env, const T convergence, const int16_t max_iterations)
{
    int16_t ctr = max_iterations;
    BLA::Matrix<n,1,T> step = BLA::Ones<n,1,T>();
    while ((ctr != 0) and (convergence < Jacobian::max_abs_value(step)))
    {
        auto A = this->jacobian(guess, env);
        auto decomp = BLA::LUDecompose(A);
        step = BLA::LUSolve(decomp, this->func_values(guess, env));
        guess += step;
    }
    return guess;
}

template<typename T, int n, int m, int p = 2>
T Jacobian::diff(const int func_idx, const int partial_idx, const BLA::Matrix<n,1,T> &x, const BLA::Matrix<m,n,T> &env)
{
    // We're going to do an pth order polynomial numerical partial differentiation of
    // one or our equations at point. In order to do that, we construct the polynomial
    // Ax^p + Bx^(p-1) + ... = y, where x = point[partial_idx] and y = funcs[func_idx](point, env)
    // We do this by computing y at p + 1 equally spaced values of x differing by diff_step.
    // Then the partial derivative at point is Apx^(p-1) + B(p-1)x^(p-2) + ...
    
    BLA::Matrix<p + 1, p + 1, T> A = BLA::Zeros<p + 1, p + 1, T>();
    BLA::Matrix<p + 1, 1, T> y = BLA::Zeros<p + 1, 1, T>();
    BLA::Matrix<p + 1, 1, T> coeff = BLA::Zeros<p + 1, 1, T>();    
    BLA::Matrix<n,1,T> x = point;

    // construct the matrix to compute coefficients A, B, ...
    x(partial_idx) += diff_step * (-p/2);
    for (uint8_t i = 0; i < (p + 1); i++)
    {
        y(i) = func[func_idx](x, env);
        for (uint8_t j = 0; j < (p + 1); j++)
        {
            A(i, j) = std::pow(x(partial_idx), (p-j));
        }
        x(partial_idx) += diff_step;
    }

    // Solve the system of linear equations for the coefficients
    auto decomp = BLA::LUDecompose(A);
    auto coeff = BLA::LUSolve(decomp, y)

    // calculate and return the derivative of the polynomial
    T result = 0
    for (uint8_t i = 0; i < p; i++)
    {
        result += coeff(i) * ((p - i)) * std::pow(point(partial_idx), ((p - i) - 1));
    }
    return result;
}
