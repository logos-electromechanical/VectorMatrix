# JacobianMatrix
An Arduino library for calculating Jacobians

# Dependencies

This library depends on https://github.com/tomstewart89/BasicLinearAlgebra for matrix representation.

# Introduction

The design brief for this library is the calculation of Jacobians of systems of arbitrary equations. The equations are provided as an array of functions with the following signature:

```
template <typename T, int n, int m>
T f(BLA::Matrix<n,1,T> x, BLA::Matrix<m,1,T> env)
```

Where ```x``` is a vector of values at which to calculate the Jacobian and ```env``` is an optional vector of values that ```f()``` may use for further internal definition.

# Theory of Operation 

This library computes the Jacobian using nth order numerical partial differentiation, where n must be an even number. This library computes the partial derivative of each function by approximating it with an nth order polynomial, which is trivial to differentiate. The test for this library only cover the n=2 case, but higher even orders should work without trouble. Note that static_assert is used to enforce this limitation -- if you attempt to set the order to anything other than a positive, non-zero even number, you will get a compilation error. 

# Usage

First, create a Jacobian object:

```

Jacobian<T, n, m> j(p);
```

Where 
T is the desired type of elements (often float or double)
n is the order of the Jacobian




