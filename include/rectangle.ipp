namespace figure {

template<Scalar T>
Rectangle<T>::Rectangle() {
    points[0] = std::make_unique<Point<T>>(0, 0);
    points[1] = std::make_unique<Point<T>>(2, 0);
    points[2] = std::make_unique<Point<T>>(2, 1);
    points[3] = std::make_unique<Point<T>>(0, 1);
}

template<Scalar T>
Rectangle<T>::Rectangle(const Point<T>& p1, const Point<T>& p2, const Point<T>& p3, const Point<T>& p4) {
    points[0] = std::make_unique<Point<T>>(p1);
    points[1] = std::make_unique<Point<T>>(p2);
    points[2] = std::make_unique<Point<T>>(p3);
    points[3] = std::make_unique<Point<T>>(p4);
}

template<Scalar T>
Rectangle<T>::Rectangle(const Rectangle<T>& other) {
    for (size_t i = 0; i < RECTANGLE_ANGLES; i++) {
        points[i] = std::make_unique<Point<T>>(*other.points[i]);
    }
}

template<Scalar T>
Rectangle<T>::Rectangle(Rectangle<T>&& other) noexcept {
    for (size_t i = 0; i < RECTANGLE_ANGLES; i++) {
        points[i] = std::move(other.points[i]);
    }
}

template<Scalar T>
Rectangle<T>& Rectangle<T>::operator=(const Rectangle<T>& other) {
    if (this == &other) {
        return *this;
    }
    
    for (size_t i = 0; i < RECTANGLE_ANGLES; i++) {
        points[i] = std::make_unique<Point<T>>(*other.points[i]);
    }
    
    return *this;
}

template<Scalar T>
Rectangle<T>& Rectangle<T>::operator=(Rectangle<T>&& other) noexcept {
    if (this == &other) {
        return *this;
    }
    
    for (size_t i = 0; i < RECTANGLE_ANGLES; i++) {
        points[i] = std::move(other.points[i]);
    }
    
    return *this;
}

template<Scalar T>
Rectangle<T>::operator double() const {
    return Area();
}

template<Scalar T>
Point<T> Rectangle<T>::Center() const {
    double cx = 0, cy = 0;
    
    for (size_t i = 0; i < RECTANGLE_ANGLES; i++) {
        cx += points[i]->x;
        cy += points[i]->y;
    }
    
    return Point<T>(static_cast<T>(cx / RECTANGLE_ANGLES), static_cast<T>(cy / RECTANGLE_ANGLES));
}

template<Scalar T>
double Rectangle<T>::Area() const {
    double side1 = Distance(*points[0], *points[1]);
    double side2 = Distance(*points[1], *points[2]);
    return side1 * side2;
}

template<Scalar T>
Point<T> Rectangle<T>::GetVertex(int idx) const {
    if (idx < 0 || idx >= RECTANGLE_ANGLES) {
        throw std::out_of_range("invalid vertex index");
    }
    
    return *points[idx];
}

template<Scalar T>
void Rectangle<T>::Print(std::ostream& stream) const {
    stream << "rectangle\n";
    
    for (size_t i = 0; i < RECTANGLE_ANGLES; i++) {
        stream << *points[i];
        
        if (i < RECTANGLE_ANGLES - 1) {
            stream << ", ";
        }
    }
}

template<Scalar T>
bool Rectangle<T>::IsValid() const {
    for (int i = 0; i < 4; ++i) {
        for (int j = i + 1; j < 4; ++j) {
            if (*points[i] == *points[j]) return false;
        }
    }
    
    double sides[4];
    for (int i = 0; i < 4; ++i) {
        int next = (i + 1) % 4;
        sides[i] = Distance(*points[i], *points[next]);
    }
    
    if (std::fabs(sides[0] - sides[2]) > EPS) return false;
    if (std::fabs(sides[1] - sides[3]) > EPS) return false;
    
    for (int i = 0; i < 4; ++i) {
        int prev = (i + 3) % 4;
        int next = (i + 1) % 4;
        
        double v1_x = points[i]->x - points[prev]->x;
        double v1_y = points[i]->y - points[prev]->y;
        double v2_x = points[next]->x - points[i]->x;
        double v2_y = points[next]->y - points[i]->y;
        
        double dot = v1_x * v2_x + v1_y * v2_y;
        if (std::fabs(dot) > EPS) return false;
    }
    
    double area = Area();
    return area > EPS;
}

template<Scalar T>
bool Rectangle<T>::operator==(const Rectangle<T>& other) const {
    for (size_t i = 0; i < RECTANGLE_ANGLES; i++) {
        if (*points[i] != *other.points[i]) {
            return false;
        }
    }
    return true;
}

template<Scalar T>
bool Rectangle<T>::operator!=(const Rectangle<T>& other) const {
    return !(*this == other);
}

}

