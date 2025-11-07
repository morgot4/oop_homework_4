#pragma once

#include "figure.h"
#include <memory>
#include <stdexcept>
#include <cmath>

namespace figure {

constexpr const int RECTANGLE_ANGLES = 4;

template<Scalar T>
class Rectangle : public Figure<T> {
    std::unique_ptr<Point<T>> points[RECTANGLE_ANGLES];
    
public:
    Rectangle();
    Rectangle(const Point<T>& p1, const Point<T>& p2, const Point<T>& p3, const Point<T>& p4);
    Rectangle(const Rectangle<T>& other);
    Rectangle(Rectangle<T>&& other) noexcept;
    ~Rectangle() override = default;
    
    Rectangle<T>& operator=(const Rectangle<T>& other);
    Rectangle<T>& operator=(Rectangle<T>&& other) noexcept;
    operator double() const override;
    
    void Print(std::ostream& stream) const override;
    Point<T> Center() const override;
    double Area() const override;
    Point<T> GetVertex(int idx) const;
    bool IsValid() const;
    
    bool operator==(const Rectangle<T>& other) const;
    bool operator!=(const Rectangle<T>& other) const;
    
    friend std::istream& operator>>(std::istream& stream, Rectangle<T>& rect) {
        for (size_t i = 0; i < RECTANGLE_ANGLES; i++) {
            T x, y;
            stream >> x >> y;
            rect.points[i] = std::make_unique<Point<T>>(x, y);
        }
        return stream;
    }
    
    friend std::ostream& operator<<(std::ostream& stream, const Rectangle<T>& rect) {
        rect.Print(stream);
        return stream;
    }
};

}

#include "rectangle.ipp"
