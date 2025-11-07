#pragma once

#include "figure.h"
#include <memory>
#include <stdexcept>
#include <cmath>

namespace figure {

constexpr const int TRAPEZOID_ANGLES = 4;

template<Scalar T>
class Trapezoid : public Figure<T> {
    std::unique_ptr<Point<T>> points[TRAPEZOID_ANGLES];
    
public:
    Trapezoid();
    Trapezoid(const Point<T>& p1, const Point<T>& p2, const Point<T>& p3, const Point<T>& p4);
    Trapezoid(const Trapezoid<T>& other);
    Trapezoid(Trapezoid<T>&& other) noexcept;
    ~Trapezoid() override = default;
    
    Trapezoid<T>& operator=(const Trapezoid<T>& other);
    Trapezoid<T>& operator=(Trapezoid<T>&& other) noexcept;
    operator double() const override;
    
    void Print(std::ostream& stream) const override;
    Point<T> Center() const override;
    double Area() const override;
    Point<T> GetVertex(int idx) const;
    bool IsValid() const;
    
    bool operator==(const Trapezoid<T>& other) const;
    bool operator!=(const Trapezoid<T>& other) const;
    
    friend std::istream& operator>>(std::istream& stream, Trapezoid<T>& trap) {
        for (size_t i = 0; i < TRAPEZOID_ANGLES; i++) {
            T x, y;
            stream >> x >> y;
            trap.points[i] = std::make_unique<Point<T>>(x, y);
        }
        return stream;
    }
    
    friend std::ostream& operator<<(std::ostream& stream, const Trapezoid<T>& trap) {
        for (size_t i = 0; i < TRAPEZOID_ANGLES; i++) {
            stream << *trap.points[i];
            if (i < TRAPEZOID_ANGLES - 1) {
                stream << ", ";
            }
        }
        return stream;
    }
};

}

#include "trapezoid.ipp"
