#include <gtest/gtest.h>
#include <memory>
#include <sstream>
#include "square.h"
#include "rectangle.h"
#include "trapezoid.h"
#include "array.h"

using namespace figure;
using namespace container;

TEST(PointTest, DefaultConstructor) {
    Point<double> p;
    EXPECT_DOUBLE_EQ(p.x, 0.0);
    EXPECT_DOUBLE_EQ(p.y, 0.0);
}

TEST(PointTest, ParameterizedConstructor) {
    Point<int> p(3, 4);
    EXPECT_EQ(p.x, 3);
    EXPECT_EQ(p.y, 4);
}

TEST(PointTest, Equality) {
    Point<double> p1(1.0, 2.0);
    Point<double> p2(1.0, 2.0);
    Point<double> p3(2.0, 3.0);
    
    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
    EXPECT_TRUE(p1 != p3);
}

TEST(SquareTest, DefaultConstructor) {
    Square<double> sq;
    EXPECT_NEAR(sq.Area(), 1.0, 1e-6);
}

TEST(SquareTest, ParameterizedConstructor) {
    Square<int> sq({0, 0}, {2, 0}, {2, 2}, {0, 2});
    EXPECT_NEAR(sq.Area(), 4.0, 1e-6);
}

TEST(SquareTest, Center) {
    Square<double> sq({0, 0}, {2, 0}, {2, 2}, {0, 2});
    Point<double> center = sq.Center();
    EXPECT_NEAR(center.x, 1.0, 1e-6);
    EXPECT_NEAR(center.y, 1.0, 1e-6);
}

TEST(SquareTest, Area) {
    Square<int> sq({0, 0}, {3, 0}, {3, 3}, {0, 3});
    EXPECT_NEAR(sq.Area(), 9.0, 1e-6);
}

TEST(SquareTest, CastToDouble) {
    Square<double> sq({0, 0}, {2, 0}, {2, 2}, {0, 2});
    double area = static_cast<double>(sq);
    EXPECT_NEAR(area, 4.0, 1e-6);
}

TEST(SquareTest, Equality) {
    Square<int> sq1({0, 0}, {2, 0}, {2, 2}, {0, 2});
    Square<int> sq2({0, 0}, {2, 0}, {2, 2}, {0, 2});
    Square<int> sq3({1, 1}, {3, 1}, {3, 3}, {1, 3});
    
    EXPECT_TRUE(sq1 == sq2);
    EXPECT_FALSE(sq1 == sq3);
    EXPECT_TRUE(sq1 != sq3);
}

TEST(SquareTest, CopyConstructor) {
    Square<double> sq1({0, 0}, {2, 0}, {2, 2}, {0, 2});
    Square<double> sq2(sq1);
    
    EXPECT_TRUE(sq1 == sq2);
    EXPECT_NEAR(sq2.Area(), 4.0, 1e-6);
}

TEST(SquareTest, MoveConstructor) {
    Square<int> sq1({0, 0}, {2, 0}, {2, 2}, {0, 2});
    Square<int> sq2(std::move(sq1));
    
    EXPECT_NEAR(sq2.Area(), 4.0, 1e-6);
}

TEST(SquareTest, CopyAssignment) {
    Square<double> sq1({0, 0}, {2, 0}, {2, 2}, {0, 2});
    Square<double> sq2;
    sq2 = sq1;
    
    EXPECT_TRUE(sq1 == sq2);
}

TEST(SquareTest, MoveAssignment) {
    Square<int> sq1({0, 0}, {3, 0}, {3, 3}, {0, 3});
    Square<int> sq2;
    sq2 = std::move(sq1);
    
    EXPECT_NEAR(sq2.Area(), 9.0, 1e-6);
}

TEST(RectangleTest, DefaultConstructor) {
    Rectangle<double> rect;
    EXPECT_NEAR(rect.Area(), 2.0, 1e-6);
}

TEST(RectangleTest, ParameterizedConstructor) {
    Rectangle<int> rect({0, 0}, {3, 0}, {3, 2}, {0, 2});
    EXPECT_NEAR(rect.Area(), 6.0, 1e-6);
}

TEST(RectangleTest, Center) {
    Rectangle<double> rect({0, 0}, {4, 0}, {4, 2}, {0, 2});
    Point<double> center = rect.Center();
    EXPECT_NEAR(center.x, 2.0, 1e-6);
    EXPECT_NEAR(center.y, 1.0, 1e-6);
}

TEST(RectangleTest, Area) {
    Rectangle<int> rect({0, 0}, {5, 0}, {5, 3}, {0, 3});
    EXPECT_NEAR(rect.Area(), 15.0, 1e-6);
}

TEST(RectangleTest, Equality) {
    Rectangle<double> rect1({0, 0}, {3, 0}, {3, 2}, {0, 2});
    Rectangle<double> rect2({0, 0}, {3, 0}, {3, 2}, {0, 2});
    Rectangle<double> rect3({1, 1}, {4, 1}, {4, 3}, {1, 3});
    
    EXPECT_TRUE(rect1 == rect2);
    EXPECT_FALSE(rect1 == rect3);
}

TEST(TrapezoidTest, DefaultConstructor) {
    Trapezoid<double> trap;
    EXPECT_GT(trap.Area(), 0.0);
}

TEST(TrapezoidTest, ParameterizedConstructor) {
    Trapezoid<int> trap({0, 0}, {4, 0}, {3, 2}, {1, 2});
    EXPECT_NEAR(trap.Area(), 6.0, 1e-6);
}

TEST(TrapezoidTest, Center) {
    Trapezoid<double> trap({0, 0}, {4, 0}, {3, 2}, {1, 2});
    Point<double> center = trap.Center();
    EXPECT_NEAR(center.x, 2.0, 1e-6);
    EXPECT_NEAR(center.y, 1.0, 1e-6);
}

TEST(TrapezoidTest, Area) {
    Trapezoid<double> trap({0, 0}, {4, 0}, {3, 2}, {1, 2});
    EXPECT_NEAR(trap.Area(), 6.0, 1e-6);
}

TEST(TrapezoidTest, Equality) {
    Trapezoid<int> trap1({0, 0}, {4, 0}, {3, 2}, {1, 2});
    Trapezoid<int> trap2({0, 0}, {4, 0}, {3, 2}, {1, 2});
    Trapezoid<int> trap3({1, 1}, {5, 1}, {4, 3}, {2, 3});
    
    EXPECT_TRUE(trap1 == trap2);
    EXPECT_FALSE(trap1 == trap3);
}

TEST(ArrayTest, DefaultConstructor) {
    Array<int> arr;
    EXPECT_EQ(arr.Size(), 0);
    EXPECT_EQ(arr.Capacity(), 0);
    EXPECT_TRUE(arr.IsEmpty());
}

TEST(ArrayTest, InitializerListConstructor) {
    Array<int> arr{1, 2, 3, 4, 5};
    EXPECT_EQ(arr.Size(), 5);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[4], 5);
}

TEST(ArrayTest, PushBack) {
    Array<int> arr;
    arr.PushBack(10);
    arr.PushBack(20);
    arr.PushBack(30);
    
    EXPECT_EQ(arr.Size(), 3);
    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 20);
    EXPECT_EQ(arr[2], 30);
}

TEST(ArrayTest, PopBack) {
    Array<int> arr{1, 2, 3};
    arr.PopBack();
    
    EXPECT_EQ(arr.Size(), 2);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
}

TEST(ArrayTest, Erase) {
    Array<int> arr{10, 20, 30, 40, 50};
    arr.Erase(2);
    
    EXPECT_EQ(arr.Size(), 4);
    EXPECT_EQ(arr[2], 40);
}

TEST(ArrayTest, EraseRange) {
    Array<int> arr{10, 20, 30, 40, 50};
    arr.Erase(1, 3);
    
    EXPECT_EQ(arr.Size(), 3);
    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 40);
    EXPECT_EQ(arr[2], 50);
}

TEST(ArrayTest, Insert) {
    Array<int> arr{10, 20, 40};
    arr.Insert(2, 30);
    
    EXPECT_EQ(arr.Size(), 4);
    EXPECT_EQ(arr[2], 30);
    EXPECT_EQ(arr[3], 40);
}

TEST(ArrayTest, Reserve) {
    Array<int> arr;
    arr.Reserve(10);
    
    EXPECT_EQ(arr.Capacity(), 10);
    EXPECT_EQ(arr.Size(), 0);
}

TEST(ArrayTest, Clear) {
    Array<int> arr{1, 2, 3, 4, 5};
    arr.Clear();
    
    EXPECT_EQ(arr.Size(), 0);
    EXPECT_TRUE(arr.IsEmpty());
}

TEST(ArrayTest, FrontAndBack) {
    Array<int> arr{10, 20, 30};
    
    EXPECT_EQ(arr.Front(), 10);
    EXPECT_EQ(arr.Back(), 30);
}

TEST(ArrayTest, AutomaticCapacityIncrease) {
    Array<int> arr;
    
    for (int i = 0; i < 10; ++i) {
        arr.PushBack(i);
    }
    
    EXPECT_EQ(arr.Size(), 10);
    EXPECT_GE(arr.Capacity(), 10);
}

TEST(ArrayFiguresTest, StoreSquares) {
    Array<Square<int>> squares;
    
    squares.PushBack(Square<int>({0, 0}, {2, 0}, {2, 2}, {0, 2}));
    squares.PushBack(Square<int>({1, 1}, {3, 1}, {3, 3}, {1, 3}));
    
    EXPECT_EQ(squares.Size(), 2);
    EXPECT_NEAR(squares[0].Area(), 4.0, 1e-6);
    EXPECT_NEAR(squares[1].Area(), 4.0, 1e-6);
}

TEST(ArrayFiguresTest, PolymorphicArray) {
    Array<std::shared_ptr<Figure<double>>> figures;
    
    figures.PushBack(std::make_shared<Square<double>>(
        Point<double>{0, 0}, Point<double>{2, 0}, Point<double>{2, 2}, Point<double>{0, 2}
    ));
    figures.PushBack(std::make_shared<Rectangle<double>>(
        Point<double>{0, 0}, Point<double>{3, 0}, Point<double>{3, 2}, Point<double>{0, 2}
    ));
    figures.PushBack(std::make_shared<Trapezoid<double>>(
        Point<double>{0, 0}, Point<double>{4, 0}, Point<double>{3, 2}, Point<double>{1, 2}
    ));
    
    EXPECT_EQ(figures.Size(), 3);
    EXPECT_NEAR(figures[0]->Area(), 4.0, 1e-6);
    EXPECT_NEAR(figures[1]->Area(), 6.0, 1e-6);
    EXPECT_NEAR(figures[2]->Area(), 6.0, 1e-6);
}

TEST(ArrayFiguresTest, TotalArea) {
    Array<std::shared_ptr<Figure<double>>> figures;
    
    figures.PushBack(std::make_shared<Square<double>>(
        Point<double>{0, 0}, Point<double>{2, 0}, Point<double>{2, 2}, Point<double>{0, 2}
    ));
    figures.PushBack(std::make_shared<Rectangle<double>>(
        Point<double>{0, 0}, Point<double>{3, 0}, Point<double>{3, 2}, Point<double>{0, 2}
    ));
    
    double total = TotalArea(figures);
    EXPECT_NEAR(total, 10.0, 1e-6);
}

TEST(ArrayFiguresTest, EraseFromFiguresArray) {
    Array<std::shared_ptr<Figure<double>>> figures;
    
    figures.PushBack(std::make_shared<Square<double>>(
        Point<double>{0, 0}, Point<double>{2, 0}, Point<double>{2, 2}, Point<double>{0, 2}
    ));
    figures.PushBack(std::make_shared<Rectangle<double>>(
        Point<double>{0, 0}, Point<double>{3, 0}, Point<double>{3, 2}, Point<double>{0, 2}
    ));
    
    EXPECT_EQ(figures.Size(), 2);
    figures.Erase(0);
    EXPECT_EQ(figures.Size(), 1);
    EXPECT_NEAR(figures[0]->Area(), 6.0, 1e-6);
}

TEST(TemplateTest, DifferentScalarTypes) {
    Square<int> sq_int({0, 0}, {2, 0}, {2, 2}, {0, 2});
    Square<double> sq_double({0.0, 0.0}, {2.5, 0.0}, {2.5, 2.5}, {0.0, 2.5});
    Square<float> sq_float({0.0f, 0.0f}, {3.0f, 0.0f}, {3.0f, 3.0f}, {0.0f, 3.0f});
    
    EXPECT_NEAR(sq_int.Area(), 4.0, 1e-6);
    EXPECT_NEAR(sq_double.Area(), 6.25, 1e-6);
    EXPECT_NEAR(sq_float.Area(), 9.0, 1e-6);
}

TEST(IOTest, SquareOutput) {
    Square<int> sq({0, 0}, {2, 0}, {2, 2}, {0, 2});
    std::ostringstream oss;
    oss << sq;
    
    std::string output = oss.str();
    EXPECT_NE(output.find("(0, 0)"), std::string::npos);
    EXPECT_NE(output.find("(2, 2)"), std::string::npos);
}

TEST(IOTest, RectangleInput) {
    Rectangle<int> rect;
    std::istringstream iss("0 0 3 0 3 2 0 2");
    iss >> rect;
    
    EXPECT_NEAR(rect.Area(), 6.0, 1e-6);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
