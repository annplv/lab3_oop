#include <iostream>
#include <vector>
#include <memory>
#include <sstream>
#include "../include/figure.h"
#include "../include/rectangle.h"
#include "../include/trapezoid.h"
#include "../include/rhombus.h"

class FigureArray {
private:
    std::vector<std::unique_ptr<Figure>> figures;

public:
    void addFigure(std::unique_ptr<Figure> figure) {
        figures.push_back(std::move(figure));
    }

    void removeFigure(int index) {
        if (index >= 1 && index <= figures.size()) {
            figures.erase(figures.begin() + (index - 1));
        }
    }

    double totalArea() const {
        double total = 0;
        for (const auto& figure : figures) {
            total += figure->area();
        }
        return total;
    }

    void printAll() const {
        for (size_t i = 0; i < figures.size(); ++i) {
            std::cout << "Figure " << (i + 1) << ":" << std::endl;
            std::cout << *figures[i] << std::endl;
            auto center = figures[i]->center();
            std::cout << "Center: (" << center.first << ", " << center.second << ")" << std::endl;
            std::cout << "Area: " << figures[i]->area() << std::endl;
            std::cout << std::end;
        }
    }

    size_t size() const {
        return figures.size();
    }
};

int main() {
    FigureArray array;

    std::cout << "Figures: 1.Rectangle, 2.Trapezoid, 3.Rhombus" << std::endl;
    std::cout << "Enter: type, x1, y1, x2, y2, x3, y3, x4, y4" << std::endl;
    std::cout << "q - quit, p - print, r - remove, t - total" << std::endl;

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::string command;
        iss >> command;

        if (command == "q") {
            break;
        }
        else if (command == "p") {
            array.printAll();
        }
        else if (command == "t") {
            std::cout << "Total area: " << array.totalArea() << std::endl;
        }
        else if (command == "r") {
            int index;
            if (iss >> index) {
                array.removeFigure(index);
                std::cout << "Removed figure " << index << std::endl;
            }
        }
        else if (command == "1" || command == "2" || command == "3") {
            try {
                int type = std::stoi(command);
                std::array<std::pair<double, double>, 4> vertices;

                for (int i = 0; i < 4; ++i) {
                    double x, y;
                    if (!(iss >> x >> y)) {
                        std::cout << "invalid data" << std::endl;
                        break;
                    }
                    vertices[i] = { x, y };
                }

                std::unique_ptr<Figure> figure;
                if (type == 1) {
                    figure = std::make_unique<Rectangle>(vertices);
                }
                else if (type == 2) {
                    figure = std::make_unique<Trapezoid>(vertices);
                }
                else if (type == 3) {
                    figure = std::make_unique<Rhombus>(vertices);
                }

                array.addFigure(std::move(figure));
                std::cout << "+" << array.size() << std::endl;

            }
            catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << std::endl;
            }
        }
        else {
            std::cout << "Unknown command" << std::endl;
        }
    }

    return 0;
}