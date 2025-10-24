#include "../include/rectangle.h"
#include <cmath>
#include <stdexcept>

Rectangle::Rectangle(const std::array<std::pair<double, double>, 4>& v)
    : vertices(v) {
    validate();
}

void Rectangle::validate() const {
    auto vec = [](const std::pair<double, double>& p1,
        const std::pair<double, double>& p2) {
            return std::make_pair(p2.first - p1.first, p2.second - p1.second);
        };

    auto dot = [](const std::pair<double, double>& v1,
        const std::pair<double, double>& v2) {
            return v1.first * v2.first + v1.second * v2.second;
        };

    auto v01 = vec(vertices[0], vertices[1]);
    auto v12 = vec(vertices[1], vertices[2]);
    auto v23 = vec(vertices[2], vertices[3]);
    auto v30 = vec(vertices[3], vertices[0]);

    if (std::abs(dot(v01, v12)) > 1e-9 ||
        std::abs(dot(v12, v23)) > 1e-9 ||
        std::abs(dot(v23, v30)) > 1e-9 ||
        std::abs(dot(v30, v01)) > 1e-9) {
        throw std::invalid_argument("Invalid rectangle");
    }
}

std::pair<double, double> Rectangle::center() const {
    double x = 0, y = 0;
    for (const auto& vertex : vertices) {
        x += vertex.first;
        y += vertex.second;
    }
    return { x / 4, y / 4 };
}

double Rectangle::area() const {
    double side1 = std::sqrt(std::pow(vertices[1].first - vertices[0].first, 2) +
        std::pow(vertices[1].second - vertices[0].second, 2));
    double side2 = std::sqrt(std::pow(vertices[2].first - vertices[1].first, 2) +
        std::pow(vertices[2].second - vertices[1].second, 2));
    return side1 * side2;
}

void Rectangle::print(std::ostream& os) const {
    os << "Rectangle vertices: ";
    for (size_t i = 0; i < vertices.size(); ++i) {
        os << "(" << vertices[i].first << ", " << vertices[i].second << ")";
        if (i != vertices.size() - 1) os << " ";
    }
}

void Rectangle::read(std::istream& is) {
    for (int i = 0; i < 4; ++i) {
        if (!(is >> vertices[i].first >> vertices[i].second)) {
            throw std::runtime_error("Failed to read rectangle vertices");
        }
    }
    validate();
}

std::unique_ptr<Figure> Rectangle::clone() const {
    return std::make_unique<Rectangle>(*this);
}

bool Rectangle::operator==(const Figure& other) const {
    const Rectangle* otherRect = dynamic_cast<const Rectangle*>(&other);
    if (!otherRect) return false;

    for (size_t i = 0; i < vertices.size(); ++i) {
        if (std::abs(vertices[i].first - otherRect->vertices[i].first) > 1e-9 ||
            std::abs(vertices[i].second - otherRect->vertices[i].second) > 1e-9) {
            return false;
        }
    }
    return true;
}