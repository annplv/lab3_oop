#include "../include/rhombus.h"
#include <cmath>
#include <stdexcept>

Rhombus::Rhombus(const std::array<std::pair<double, double>, 4>& v)
    : vertices(v) {
    validate();
}

void Rhombus::validate() const {
    auto distance = [](const std::pair<double, double>& p1,
        const std::pair<double, double>& p2) {
            return std::sqrt(std::pow(p2.first - p1.first, 2) +
                std::pow(p2.second - p1.second, 2));
        };

    double side1 = distance(vertices[0], vertices[1]);
    double side2 = distance(vertices[1], vertices[2]);
    double side3 = distance(vertices[2], vertices[3]);
    double side4 = distance(vertices[3], vertices[0]);

    if (std::abs(side1 - side2) > 1e-9 ||
        std::abs(side2 - side3) > 1e-9 ||
        std::abs(side3 - side4) > 1e-9) {
        throw std::invalid_argument("Invalid rhombus");
    }
}

std::pair<double, double> Rhombus::center() const {
    double x = 0, y = 0;
    for (const auto& vertex : vertices) {
        x += vertex.first;
        y += vertex.second;
    }
    return { x / 4, y / 4 };
}

double Rhombus::area() const {
    auto distance = [](const std::pair<double, double>& p1,
        const std::pair<double, double>& p2) {
            return std::sqrt(std::pow(p2.first - p1.first, 2) +
                std::pow(p2.second - p1.second, 2));
        };

    double diag1 = distance(vertices[0], vertices[2]);
    double diag2 = distance(vertices[1], vertices[3]);

    return 0.5 * diag1 * diag2;
}

void Rhombus::print(std::ostream& os) const {
    os << "Rhombus vertices: ";
    for (size_t i = 0; i < vertices.size(); ++i) {
        os << "(" << vertices[i].first << ", " << vertices[i].second << ")";
        if (i != vertices.size() - 1) os << " ";
    }
}

void Rhombus::read(std::istream& is) {
    for (int i = 0; i < 4; ++i) {
        if (!(is >> vertices[i].first >> vertices[i].second)) {
            throw std::runtime_error("Failed to read rhombus vertices");
        }
    }
    validate();
}

std::unique_ptr<Figure> Rhombus::clone() const {
    return std::make_unique<Rhombus>(*this);
}

bool Rhombus::operator==(const Figure& other) const {
    const Rhombus* otherRhombus = dynamic_cast<const Rhombus*>(&other);
    if (!otherRhombus) return false;

    for (size_t i = 0; i < vertices.size(); ++i) {
        if (std::abs(vertices[i].first - otherRhombus->vertices[i].first) > 1e-9 ||
            std::abs(vertices[i].second - otherRhombus->vertices[i].second) > 1e-9) {
            return false;
        }
    }
    return true;
}
