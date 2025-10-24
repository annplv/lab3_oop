#include "../include/trapezoid.h"
#include <cmath>
#include <stdexcept>

Trapezoid::Trapezoid(const std::array<std::pair<double, double>, 4>& v)
    : vertices(v) {
    validate();
}

void Trapezoid::validate() const {
    auto is_parallel = [](const std::pair<double, double>& p1,
        const std::pair<double, double>& p2,
        const std::pair<double, double>& p3,
        const std::pair<double, double>& p4) {
            double dx1 = p2.first - p1.first;
            double dy1 = p2.second - p1.second;
            double dx2 = p4.first - p3.first;
            double dy2 = p4.second - p3.second;
            return std::abs(dx1 * dy2 - dy1 * dx2) < 1e-9;
        };

    if (!is_parallel(vertices[0], vertices[1], vertices[2], vertices[3]) &&
        !is_parallel(vertices[1], vertices[2], vertices[3], vertices[0])) {
        throw std::invalid_argument("Invalid trapezoid");
    }
}

std::pair<double, double> Trapezoid::center() const {
    double x = 0, y = 0;
    for (const auto& vertex : vertices) {
        x += vertex.first;
        y += vertex.second;
    }
    return { x / 4, y / 4 };
}

double Trapezoid::area() const {
    auto length = [](const std::pair<double, double>& p1,
        const std::pair<double, double>& p2) {
            return std::sqrt(std::pow(p2.first - p1.first, 2) +
                std::pow(p2.second - p1.second, 2));
        };

    auto distance = [](const std::pair<double, double>& p1,
        const std::pair<double, double>& p2,
        const std::pair<double, double>& p3) {
            double A = p2.second - p1.second;
            double B = p1.first - p2.first;
            double C = p2.first * p1.second - p1.first * p2.second;
            return std::abs(A * p3.first + B * p3.second + C) /
                std::sqrt(A * A + B * B);
        };

    double base1 = length(vertices[0], vertices[1]);
    double base2 = length(vertices[2], vertices[3]);
    double height = distance(vertices[0], vertices[1], vertices[2]);

    return 0.5 * (base1 + base2) * height;
}

void Trapezoid::print(std::ostream& os) const {
    os << "Trapezoid vertices: ";
    for (size_t i = 0; i < vertices.size(); ++i) {
        os << "(" << vertices[i].first << ", " << vertices[i].second << ")";
        if (i != vertices.size() - 1) os << " ";
    }
}

void Trapezoid::read(std::istream& is) {
    for (int i = 0; i < 4; ++i) {
        if (!(is >> vertices[i].first >> vertices[i].second)) {
            throw std::runtime_error("Failed to read trapezoid vertices");
        }
    }
    validate();
}

std::unique_ptr<Figure> Trapezoid::clone() const {
    return std::make_unique<Trapezoid>(*this);
}

bool Trapezoid::operator==(const Figure& other) const {
    const Trapezoid* otherTrap = dynamic_cast<const Trapezoid*>(&other);
    if (!otherTrap) return false;

    for (size_t i = 0; i < vertices.size(); ++i) {
        if (std::abs(vertices[i].first - otherTrap->vertices[i].first) > 1e-9 ||
            std::abs(vertices[i].second - otherTrap->vertices[i].second) > 1e-9) {
            return false;
        }
    }
    return true;
}