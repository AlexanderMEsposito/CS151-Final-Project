#pragma once


class Complex
{

public:

    float x {};
    float y {};

    Complex() {}
    Complex(float a, float b): x(a), y(b) {}

    // Operator overloads
    Complex operator+(const Complex& other);
    Complex operator-(const Complex& other);

    Complex operator*(const Complex& other);
    Complex operator*(float k);
    
    Complex operator/(const Complex& other);

    // Modifying operations
    Complex& add(const Complex& other);
    Complex& multiply(const Complex& other);
    Complex& scale(float k);
    

};


