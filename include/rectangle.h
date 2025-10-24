#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "figure.h"
#include <array>

class Rectangle : public Figure {
private:
    std::array<std::pair<double, double>, 4> vertices;
    void validate() const;

public:
    Rectangle() = default;
    Rectangle(const std::array<std::pair<double, double>, 4>& v);

    Rectangle(const Rectangle& other) = default;
    Rectangle(Rectangle&& other) = default;
    Rectangle& operator=(const Rectangle& other) = default;
    Rectangle& operator=(Rectangle&& other) = default;

    std::pair<double, double> center() const override;
    double area() const override;
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;
    std::unique_ptr<Figure> clone() const override;

    bool operator==(const Figure& other) const override;
};

#endif