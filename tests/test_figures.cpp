#include <gtest/gtest.h>
#include "../include/rectangle.h"
#include "../include/trapezoid.h"
#include "../include/rhombus.h"

TEST(RectangleTest, AreaCalculation) {
    std::array<std::pair<double, double>, 4> vertices = {
        std::make_pair(0.0, 0.0),
        std::make_pair(4.0, 0.0),
        std::make_pair(4.0, 3.0),
        std::make_pair(0.0, 3.0)
    };

    Rectangle rect(vertices);
    EXPECT_NEAR(rect.area(), 12.0, 1e-9);
}

TEST(RectangleTest, CenterCalculation) {
    std::array<std::pair<double, double>, 4> vertices = {
        std::make_pair(0.0, 0.0),
        std::make_pair(4.0, 0.0),
        std::make_pair(4.0, 4.0),
        std::make_pair(0.0, 4.0)
    };

    Rectangle rect(vertices);
    auto center = rect.center();
    EXPECT_NEAR(center.first, 2.0, 1e-9);
    EXPECT_NEAR(center.second, 2.0, 1e-9);
}

TEST(TrapezoidTest, AreaCalculation) {
    std::array<std::pair<double, double>, 4> vertices = {
        std::make_pair(0.0, 0.0),
        std::make_pair(8.0, 0.0),
        std::make_pair(6.0, 4.0),
        std::make_pair(2.0, 4.0)
    };

    Trapezoid trap(vertices);
    EXPECT_NEAR(trap.area(), 24.0, 1e-9);
}

TEST(RhombusTest, AreaCalculation) {
    std::array<std::pair<double, double>, 4> vertices = {
        std::make_pair(0.0, 0.0),
        std::make_pair(3.0, 4.0),
        std::make_pair(6.0, 0.0),
        std::make_pair(3.0, -4.0)
    };

    Rhombus rhombus(vertices);
    EXPECT_NEAR(rhombus.area(), 24.0, 1e-9);
}

TEST(FigureTest, DoubleConversion) {
    std::array<std::pair<double, double>, 4> vertices = {
        std::make_pair(0.0, 0.0),
        std::make_pair(4.0, 0.0),
        std::make_pair(4.0, 3.0),
        std::make_pair(0.0, 3.0)
    };

    Rectangle rect(vertices);
    double area = static_cast<double>(rect);
    EXPECT_NEAR(area, 12.0, 1e-9);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}


TEST(FigureTest, EqualityComparison) {
    std::array<std::pair<double, double>, 4> vertices1 = {
        std::make_pair(0.0, 0.0),
        std::make_pair(4.0, 0.0),
        std::make_pair(4.0, 3.0),
        std::make_pair(0.0, 3.0)
    };

    std::array<std::pair<double, double>, 4> vertices2 = {
        std::make_pair(0.0, 0.0),
        std::make_pair(4.0, 0.0),
        std::make_pair(4.0, 3.0),
        std::make_pair(0.0, 3.0)
    };

    Rectangle rect1(vertices1);
    Rectangle rect2(vertices2);

    EXPECT_TRUE(rect1 == rect2);
}

TEST(FigureTest, InequalityComparison) {
    std::array<std::pair<double, double>, 4> vertices1 = {
        std::make_pair(0.0, 0.0),
        std::make_pair(4.0, 0.0),
        std::make_pair(4.0, 3.0),
        std::make_pair(0.0, 3.0)
    };

    std::array<std::pair<double, double>, 4> vertices2 = {
        std::make_pair(0.0, 0.0),
        std::make_pair(5.0, 0.0),
        std::make_pair(5.0, 3.0),
        std::make_pair(0.0, 3.0)
    };

    Rectangle rect1(vertices1);
    Rectangle rect2(vertices2);

    EXPECT_TRUE(rect1 != rect2);
}

TEST(FigureTest, DifferentTypesComparison) {
    std::array<std::pair<double, double>, 4> vertices = {
        std::make_pair(0.0, 0.0),
        std::make_pair(4.0, 0.0),
        std::make_pair(4.0, 3.0),
        std::make_pair(0.0, 3.0)
    };

    Rectangle rect(vertices);
    Trapezoid trap(vertices);

    EXPECT_FALSE(rect == trap);
}