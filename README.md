# VectorMatrix
An Arduino library for doing vector and matrix operations

## Introduction
The design brief for this library is vector and matrix library that implements the core operations (addition, multiplication, transposition, dot product, cross product, and inversion) for vectors and square matrices with the following properties:

-- All memory allocated on the stack
-- Minimum memory usage (i.e. ability to do operations like transposition and inversion in place) 
-- Agnostic about type, as long as it's numerical
-- Checking for bounds etc at compile time rather than run time. 

In order to accomplish this, the Vector and Matrix types are templated. So, to declare a three dimensional vector, you declare it as ```Vector<double, 3>```, where ```double``` is the type of each element, and ```3``` is the number of elements in the vector. Similarly, ```Matrix<double, 3>``` declares a square 3x3 matrix where each element is a ```double```. This allows the library to use ```static_assert()``` to check that when you try to multiply two matrices or take the dot product of two vectors they are both the same size. Otherwise, we'd have to do something with return values or worse, throw exceptions. 
