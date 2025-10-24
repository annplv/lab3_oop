#ifndef RHOMBUS_H
#define RHOMBUS_H

#include "figure.h"
#include <array>

class Rhombus : public Figure {
private:
    std::array<std::pair<double, double>, 4> vertices;
    void validate() const;

public:
    Rhombus() = default;
    Rhombus(const std::array<std::pair<double, double>, 4>& v);

    Rhombus(const Rhombus& other) = default;
    Rhombus(Rhombus&& other) = default;
    Rhombus& operator=(const Rhombus& other) = default;
    Rhombus& operator=(Rhombus&& other) = default;

    std::pair<double, double> center() const override;
    double area() const override;
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;
    std::unique_ptr<Figure> clone() const override;

    bool operator==(const Figure& other) const override;
};

#endif