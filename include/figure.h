#pragma once

#include <iostream>
#include <memory>
#include <cmath>
#include <concepts>

namespace figure {

const double EPS = 1e-9;

template<typename T>
concept Scalar = std::is_scalar_v<T>;

template<Scalar T>
struct Point {
    T x, y;
    
    Point();
    Point(T _x, T _y);
};

template<Scalar T>
bool operator==(const Point<T>& val1, const Point<T>& val2);

template<Scalar T>
bool operator!=(const Point<T>& val1, const Point<T>& val2);

template<Scalar T>
std::ostream& operator<<(std::ostream& stream, const Point<T>& point);

template<Scalar T>
std::istream& operator>>(std::istream& stream, Point<T>& point);

template<Scalar T>
double Distance(const Point<T>& a, const Point<T>& b);

template<Scalar T>
class Figure {
public:
    virtual Point<T> Center() const = 0;
    virtual double Area() const = 0;
    virtual void Print(std::ostream& stream) const = 0;
    virtual operator double() const = 0;
    virtual ~Figure() = default;
};

template<Scalar T>
std::ostream& operator<<(std::ostream& stream, const Figure<T>& fig);

}

#include "figure.ipp"
