#pragma once

#include "figure.h"
#include <memory>
#include <stdexcept>
#include <cmath>

namespace figure {

constexpr const int SQUARE_ANGLES = 4;

template<Scalar T>
class Square : public Figure<T> {
    std::unique_ptr<Point<T>> points[SQUARE_ANGLES];
    
public:
    Square();
    Square(const Point<T>& p1, const Point<T>& p2, const Point<T>& p3, const Point<T>& p4);
    Square(const Square<T>& other);
    Square(Square<T>&& other) noexcept;
    ~Square() override = default;
    
    Square<T>& operator=(const Square<T>& other);
    Square<T>& operator=(Square<T>&& other) noexcept;
    operator double() const override;
    
    void Print(std::ostream& stream) const override;
    Point<T> Center() const override;
    double Area() const override;
    Point<T> GetVertex(int idx) const;
    bool IsValid() const;
    
    bool operator==(const Square<T>& other) const;
    bool operator!=(const Square<T>& other) const;
    
    friend std::istream& operator>>(std::istream& stream, Square<T>& sq) {
        for (size_t i = 0; i < SQUARE_ANGLES; i++) {
            T x, y;
            stream >> x >> y;
            sq.points[i] = std::make_unique<Point<T>>(x, y);
        }
        return stream;
    }
    
    friend std::ostream& operator<<(std::ostream& stream, const Square<T>& sq) {
        for (size_t i = 0; i < SQUARE_ANGLES; i++) {
            stream << *sq.points[i];
            if (i < SQUARE_ANGLES - 1) {
                stream << ", ";
            }
        }
        return stream;
    }
};

}

#include "square.ipp"
