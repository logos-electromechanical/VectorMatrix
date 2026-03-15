#pragma once

#include "Arduino.h"
#include "BasicLinearAlgebra.h"

template<typename T, int n, int m, int p = 2>
class Jacobian
{
    public:

        typedef T(*jfunc_ptr)(BLA::Matrix<n,1,T> x, BLA::Matrix<m,1,T> env);
        
        Jacobian(const jfunc_ptr *functions, T step_size = 0.01) 
        {
            static_assert(((p > 0) and ((p % 2) == 0)), "Differentiation order must be an even integer greater than or equal to 2");
            diff_step = step_size;
            for (uint8_t i = 0; i < n; i++) { funcs[i] = functions[i]; }
        }

        void set_diff_step(T step) { diff_step = step; }

        const jfunc_ptr* get_functions() { return funcs; }

        BLA::Matrix<n,n,T> jacobian(const BLA::Matrix<n,1,T> &x, const BLA::Matrix<m,n,T> &env)
        {
            BLA::Matrix<n,n,T> result = BLA::Zeros<n,n,T>();
            for (uint8_t i = 0; i < n; i++) 
            {
                for (uint8_t i = 0; i < n; i++)
                {
                    result(i,j) = this->diff(i, j, x, env);
                }
            }
        }

        BLA::Matrix<n,1,T> func_values(const BLA::Matrix<n,1,T> &x, const BLA::Matrix<m,n,T> &env)
        {
            BLA::Matrix<n,1,T> result = BLA::Zeros<n,1,T>();
            for (uint8_t i = 0; i < n; n++)
            {
                result(i) = funcs[i](x, env);
            }
            return result;
        }

        static T max_abs_value(const BLA::Matrix &x)
        {
            T max = 0;
            for (uint8_t i = 0; i < x.rows; i++)
            {
                for (uint8_t j = 0; j < x.cols; j++) 
                {
                    if (abs(x(i,j) > max)) { max = abs(x(i,j)); }
                }
            }
            return max;
        }

        BLA::Matrix<n,1,T> roots(BLA::Matrix<n,1,T> &guess, const BLA::Matrix<m,n,T> &env, const T convergence = 0.000001, const int16_t max_iterations = 20);

    private:
        constexpr uint8_t diff_order = p;
        T diff_step;

        jfunc_ptr[n] funcs;

        T diff(const int func_idx, const int partial_idx, const BLA::Matrix<n,1,T> &x, const BLA::Matrix<m,n,T> &env);

};