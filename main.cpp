#include <iostream>
#include <memory>
#include "square.h"
#include "rectangle.h"
#include "trapezoid.h"
#include "array.h"

int main() {
    using namespace figure;
    using namespace container;

    std::cout << "=== Template Figures Demo ===" << std::endl;
    std::cout << std::endl;

    std::cout << "--- Figures with double type ---" << std::endl;
    Square<double> sq({0.0, 0.0}, {2.0, 0.0}, {2.0, 2.0}, {0.0, 2.0});
    Rectangle<double> rect({0.0, 0.0}, {3.0, 0.0}, {3.0, 2.0}, {0.0, 2.0});
    Trapezoid<double> trap({0.0, 0.0}, {4.0, 0.0}, {3.0, 2.0}, {1.0, 2.0});
    
    std::cout << "Square: " << sq << std::endl;
    std::cout << "Area: " << sq.Area() << std::endl;
    std::cout << "Center: " << sq.Center() << std::endl;
    std::cout << "Double cast: " << static_cast<double>(sq) << std::endl;
    std::cout << std::endl;
    
    std::cout << "Rectangle: " << rect << std::endl;
    std::cout << "Area: " << rect.Area() << std::endl;
    std::cout << "Center: " << rect.Center() << std::endl;
    std::cout << std::endl;
    
    std::cout << "Trapezoid: " << trap << std::endl;
    std::cout << "Area: " << trap.Area() << std::endl;
    std::cout << "Center: " << trap.Center() << std::endl;
    std::cout << std::endl;

    std::cout << "--- Figures with int type ---" << std::endl;
    Square<int> sq_int({0, 0}, {3, 0}, {3, 3}, {0, 3});
    Rectangle<int> rect_int({0, 0}, {4, 0}, {4, 2}, {0, 2});
    
    std::cout << "Square<int>: " << sq_int << std::endl;
    std::cout << "Area: " << sq_int.Area() << std::endl;
    std::cout << "Center: " << sq_int.Center() << std::endl;
    std::cout << std::endl;

    std::cout << "=== Array<shared_ptr<Figure<double>>> ===" << std::endl;
    Array<std::shared_ptr<Figure<double>>> figures;
    
    figures.PushBack(std::make_shared<Square<double>>(Point<double>{0, 0}, Point<double>{2, 0}, Point<double>{2, 2}, Point<double>{0, 2}));
    figures.PushBack(std::make_shared<Rectangle<double>>(Point<double>{0, 0}, Point<double>{3, 0}, Point<double>{3, 2}, Point<double>{0, 2}));
    figures.PushBack(std::make_shared<Trapezoid<double>>(Point<double>{0, 0}, Point<double>{4, 0}, Point<double>{3, 2}, Point<double>{1, 2}));
    
    std::cout << "Array size: " << figures.Size() << std::endl;
    std::cout << "Array capacity: " << figures.Capacity() << std::endl;
    std::cout << "Total area: " << TotalArea(figures) << std::endl;
    std::cout << std::endl;
    
    PrintCenters(figures);
    std::cout << std::endl;
    PrintAreas(figures);
    std::cout << std::endl;

    std::cout << "=== Array<Square<int>> ===" << std::endl;
    Array<Square<int>> squares;
    
    squares.PushBack(Square<int>({0, 0}, {2, 0}, {2, 2}, {0, 2}));
    squares.PushBack(Square<int>({1, 1}, {4, 1}, {4, 4}, {1, 4}));
    
    std::cout << "Squares array size: " << squares.Size() << std::endl;
    for (size_t i = 0; i < squares.Size(); ++i) {
        std::cout << "Square " << (i + 1) << ": " << squares[i] << std::endl;
        std::cout << "Area: " << squares[i].Area() << std::endl;
        std::cout << "Center: " << squares[i].Center() << std::endl;
    }
    std::cout << std::endl;

    std::cout << "=== Array<Rectangle<double>> ===" << std::endl;
    Array<Rectangle<double>> rectangles;
    
    rectangles.PushBack(Rectangle<double>({0, 0}, {3, 0}, {3, 2}, {0, 2}));
    rectangles.PushBack(Rectangle<double>({1, 1}, {5, 1}, {5, 3}, {1, 3}));
    
    std::cout << "Rectangles array size: " << rectangles.Size() << std::endl;
    for (size_t i = 0; i < rectangles.Size(); ++i) {
        std::cout << "Rectangle " << (i + 1) << " area: " << rectangles[i].Area() << std::endl;
    }
    std::cout << std::endl;

    std::cout << "=== Comparison operators ===" << std::endl;
    Square<int> sq1({0, 0}, {2, 0}, {2, 2}, {0, 2});
    Square<int> sq2({0, 0}, {2, 0}, {2, 2}, {0, 2});
    Square<int> sq3({1, 1}, {3, 1}, {3, 3}, {1, 3});
    
    std::cout << "sq1 == sq2: " << (sq1 == sq2 ? "true" : "false") << std::endl;
    std::cout << "sq1 != sq3: " << (sq1 != sq3 ? "true" : "false") << std::endl;
    std::cout << std::endl;

    std::cout << "=== Erase from array ===" << std::endl;
    std::cout << "Size before erase: " << figures.Size() << std::endl;
    figures.Erase(1);
    std::cout << "Size after erase: " << figures.Size() << std::endl;
    std::cout << "Total area after erase: " << TotalArea(figures) << std::endl;
    std::cout << std::endl;

    std::cout << "=== Capacity increase demo ===" << std::endl;
    Array<std::shared_ptr<Figure<int>>> int_figures;
    std::cout << "Initial capacity: " << int_figures.Capacity() << std::endl;
    
    for (int i = 0; i < 5; ++i) {
        int_figures.PushBack(std::make_shared<Square<int>>(
            Point<int>{i, i}, Point<int>{i+2, i}, Point<int>{i+2, i+2}, Point<int>{i, i+2}
        ));
        std::cout << "After push " << (i+1) << " - Size: " << int_figures.Size() 
                  << ", Capacity: " << int_figures.Capacity() << std::endl;
    }
    std::cout << std::endl;

    std::cout << "=== Program completed ===" << std::endl;
    
    return 0;
}
