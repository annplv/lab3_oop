#ifndef TRAPEZOID_H
#define TRAPEZOID_H

#include "figure.h"
#include <array>

class Trapezoid : public Figure {
private:
    std::array<std::pair<double, double>, 4> vertices;
    void validate() const;

public:
    Trapezoid() = default;
    Trapezoid(const std::array<std::pair<double, double>, 4>& v);

    Trapezoid(const Trapezoid& other) = default;
    Trapezoid(Trapezoid&& other) = default;
    Trapezoid& operator=(const Trapezoid& other) = default;
    Trapezoid& operator=(Trapezoid&& other) = default;

    std::pair<double, double> center() const override;
    double area() const override;
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;
    std::unique_ptr<Figure> clone() const override;

    bool operator==(const Figure& other) const override;
};

#endif