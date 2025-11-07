namespace figure {

template<Scalar T>
Trapezoid<T>::Trapezoid() {
    points[0] = std::make_unique<Point<T>>(0, 0);
    points[1] = std::make_unique<Point<T>>(3, 0);
    points[2] = std::make_unique<Point<T>>(2, 2);
    points[3] = std::make_unique<Point<T>>(1, 2);
}

template<Scalar T>
Trapezoid<T>::Trapezoid(const Point<T>& p1, const Point<T>& p2, const Point<T>& p3, const Point<T>& p4) {
    points[0] = std::make_unique<Point<T>>(p1);
    points[1] = std::make_unique<Point<T>>(p2);
    points[2] = std::make_unique<Point<T>>(p3);
    points[3] = std::make_unique<Point<T>>(p4);
}

template<Scalar T>
Trapezoid<T>::Trapezoid(const Trapezoid<T>& other) {
    for (size_t i = 0; i < TRAPEZOID_ANGLES; i++) {
        points[i] = std::make_unique<Point<T>>(*other.points[i]);
    }
}

template<Scalar T>
Trapezoid<T>::Trapezoid(Trapezoid<T>&& other) noexcept {
    for (size_t i = 0; i < TRAPEZOID_ANGLES; i++) {
        points[i] = std::move(other.points[i]);
    }
}

template<Scalar T>
Trapezoid<T>& Trapezoid<T>::operator=(const Trapezoid<T>& other) {
    if (this == &other) {
        return *this;
    }
    
    for (size_t i = 0; i < TRAPEZOID_ANGLES; i++) {
        points[i] = std::make_unique<Point<T>>(*other.points[i]);
    }
    
    return *this;
}

template<Scalar T>
Trapezoid<T>& Trapezoid<T>::operator=(Trapezoid<T>&& other) noexcept {
    if (this == &other) {
        return *this;
    }
    
    for (size_t i = 0; i < TRAPEZOID_ANGLES; i++) {
        points[i] = std::move(other.points[i]);
    }
    
    return *this;
}

template<Scalar T>
Trapezoid<T>::operator double() const {
    return Area();
}

template<Scalar T>
Point<T> Trapezoid<T>::Center() const {
    double cx = 0, cy = 0;
    
    for (size_t i = 0; i < TRAPEZOID_ANGLES; i++) {
        cx += points[i]->x;
        cy += points[i]->y;
    }
    
    return Point<T>(static_cast<T>(cx / TRAPEZOID_ANGLES), static_cast<T>(cy / TRAPEZOID_ANGLES));
}

template<Scalar T>
double Trapezoid<T>::Area() const {
    double sum = 0;
    for (int i = 0; i < TRAPEZOID_ANGLES; i++) {
        int next = (i + 1) % TRAPEZOID_ANGLES;
        sum += points[i]->x * points[next]->y - points[next]->x * points[i]->y;
    }
    return std::fabs(sum) / 2.0;
}

template<Scalar T>
Point<T> Trapezoid<T>::GetVertex(int idx) const {
    if (idx < 0 || idx >= TRAPEZOID_ANGLES) {
        throw std::out_of_range("invalid vertex index");
    }
    
    return *points[idx];
}

template<Scalar T>
void Trapezoid<T>::Print(std::ostream& stream) const {
    stream << "trapezoid\n";
    
    for (size_t i = 0; i < TRAPEZOID_ANGLES; i++) {
        stream << *points[i];
        
        if (i < TRAPEZOID_ANGLES - 1) {
            stream << ", ";
        }
    }
}

template<Scalar T>
bool Trapezoid<T>::IsValid() const {
    for (int i = 0; i < 4; ++i) {
        for (int j = i + 1; j < 4; ++j) {
            if (*points[i] == *points[j]) return false;
        }
    }
    
    double area = Area();
    return area > EPS;
}

template<Scalar T>
bool Trapezoid<T>::operator==(const Trapezoid<T>& other) const {
    for (size_t i = 0; i < TRAPEZOID_ANGLES; i++) {
        if (*points[i] != *other.points[i]) {
            return false;
        }
    }
    return true;
}

template<Scalar T>
bool Trapezoid<T>::operator!=(const Trapezoid<T>& other) const {
    return !(*this == other);
}

}

