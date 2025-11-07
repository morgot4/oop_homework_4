namespace figure {

template<Scalar T>
Square<T>::Square() {
    points[0] = std::make_unique<Point<T>>(0, 0);
    points[1] = std::make_unique<Point<T>>(1, 0);
    points[2] = std::make_unique<Point<T>>(1, 1);
    points[3] = std::make_unique<Point<T>>(0, 1);
}

template<Scalar T>
Square<T>::Square(const Point<T>& p1, const Point<T>& p2, const Point<T>& p3, const Point<T>& p4) {
    points[0] = std::make_unique<Point<T>>(p1);
    points[1] = std::make_unique<Point<T>>(p2);
    points[2] = std::make_unique<Point<T>>(p3);
    points[3] = std::make_unique<Point<T>>(p4);
}

template<Scalar T>
Square<T>::Square(const Square<T>& other) {
    for (size_t i = 0; i < SQUARE_ANGLES; i++) {
        points[i] = std::make_unique<Point<T>>(*other.points[i]);
    }
}

template<Scalar T>
Square<T>::Square(Square<T>&& other) noexcept {
    for (size_t i = 0; i < SQUARE_ANGLES; i++) {
        points[i] = std::move(other.points[i]);
    }
}

template<Scalar T>
Square<T>& Square<T>::operator=(const Square<T>& other) {
    if (this == &other) {
        return *this;
    }
    
    for (size_t i = 0; i < SQUARE_ANGLES; i++) {
        points[i] = std::make_unique<Point<T>>(*other.points[i]);
    }
    
    return *this;
}

template<Scalar T>
Square<T>& Square<T>::operator=(Square<T>&& other) noexcept {
    if (this == &other) {
        return *this;
    }
    
    for (size_t i = 0; i < SQUARE_ANGLES; i++) {
        points[i] = std::move(other.points[i]);
    }
    
    return *this;
}

template<Scalar T>
Square<T>::operator double() const {
    return Area();
}

template<Scalar T>
Point<T> Square<T>::Center() const {
    double cx = 0, cy = 0;
    
    for (size_t i = 0; i < SQUARE_ANGLES; i++) {
        cx += points[i]->x;
        cy += points[i]->y;
    }
    
    return Point<T>(static_cast<T>(cx / SQUARE_ANGLES), static_cast<T>(cy / SQUARE_ANGLES));
}

template<Scalar T>
double Square<T>::Area() const {
    double side = Distance(*points[0], *points[1]);
    return side * side;
}

template<Scalar T>
Point<T> Square<T>::GetVertex(int idx) const {
    if (idx < 0 || idx >= SQUARE_ANGLES) {
        throw std::out_of_range("invalid vertex index");
    }
    
    return *points[idx];
}

template<Scalar T>
void Square<T>::Print(std::ostream& stream) const {
    stream << "square\n";
    
    for (size_t i = 0; i < SQUARE_ANGLES; i++) {
        stream << *points[i];
        
        if (i < SQUARE_ANGLES - 1) {
            stream << ", ";
        }
    }
}

template<Scalar T>
bool Square<T>::IsValid() const {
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
    
    for (int i = 1; i < 4; ++i) {
        if (std::fabs(sides[i] - sides[0]) > EPS) return false;
    }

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
bool Square<T>::operator==(const Square<T>& other) const {
    for (size_t i = 0; i < SQUARE_ANGLES; i++) {
        if (*points[i] != *other.points[i]) {
            return false;
        }
    }
    return true;
}

template<Scalar T>
bool Square<T>::operator!=(const Square<T>& other) const {
    return !(*this == other);
}

}

