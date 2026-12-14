#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <stdexcept>

#ifdef _MSC_VER
#pragma execution_character_set("utf-8")
#endif

#ifdef _WIN32
extern "C" __declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int);
#endif

constexpr double PI = 3.14159265358979323846;

class Figure {
public:
    virtual ~Figure() = default;
    virtual double area() const = 0;
    virtual void printInfo() const = 0;
};

class Rectangle : public Figure {
private:
    double a;
    double b;
public:
    Rectangle(double a, double b) : a(a), b(b) {
        if (a <= 0 || b <= 0) {
            throw std::invalid_argument("Сторони прямокутника повинні бути додатними.");
        }
    }

    double area() const override {
        return a * b;
    }

    void printInfo() const override {
        std::cout << "Прямокутник (a = " << std::fixed << std::setprecision(2) << a
            << ", b = " << b << ") -> Площа S = " << area() << std::endl;
    }
};

class Circle : public Figure {
private:
    double r;
public:
    explicit Circle(double r) : r(r) {
        if (r <= 0) {
            throw std::invalid_argument("Радіус кола повинен бути додатним.");
        }
    }

    double area() const override {
        return PI * r * r;
    }

    void printInfo() const override {
        std::cout << "Коло (r = " << std::fixed << std::setprecision(2) << r
            << ") -> Площа S = " << area() << std::endl;
    }
};

class RightTriangle : public Figure {
private:
    double a;
    double b;
public:
    RightTriangle(double a, double b) : a(a), b(b) {
        if (a <= 0 || b <= 0) {
            throw std::invalid_argument("Катети трикутника повинні бути додатними.");
        }
    }

    double area() const override {
        return (a * b) / 2.0;
    }

    void printInfo() const override {
        std::cout << "Прямокутний трикутник (a = " << std::fixed << std::setprecision(2) << a
            << ", b = " << b << ") -> Площа S = " << area() << std::endl;
    }
};

class Trapezoid : public Figure {
private:
    double a;
    double b;
    double h;
public:
    Trapezoid(double a, double b, double h) : a(a), b(b), h(h) {
        if (a <= 0 || b <= 0 || h <= 0) {
            throw std::invalid_argument("Основи та висота трапеції повинні бути додатними.");
        }
    }

    double area() const override {
        return (a + b) * h / 2.0;
    }

    void printInfo() const override {
        std::cout << "Трапеція (a = " << std::fixed << std::setprecision(2) << a
            << ", b = " << b << ", h = " << h << ") -> Площа S = " << area() << std::endl;
    }
};

void runTestSet(const std::string& title, const std::vector<Figure*>& figures) {
    std::cout << "=== " << title << " ===" << std::endl;
    for (const Figure* fig : figures) {
        fig->printInfo();
    }
    std::cout << std::endl;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif

    try {
        std::vector<Figure*> set1 = {
            new Rectangle(5.0, 4.0),
            new Circle(3.0),
            new RightTriangle(6.0, 8.0),
            new Trapezoid(4.0, 10.0, 5.0)
        };
        runTestSet("Комплект вхідних даних №1", set1);

        Figure& ref = *set1[1];
        std::cout << "Виклик area() через посилання Figure&: "
            << std::fixed << std::setprecision(2) << ref.area() << "\n\n";

        for (Figure* fig : set1) {
            delete fig;
        }

        std::vector<Figure*> set2 = {
            new Rectangle(7.5, 2.4),
            new Circle(5.5),
            new RightTriangle(3.5, 4.2),
            new Trapezoid(6.2, 8.8, 3.0)
        };
        runTestSet("Комплект вхідних даних №2", set2);

        for (Figure* fig : set2) {
            delete fig;
        }
    }
    catch (const std::exception& ex) {
        std::cerr << "Помилка вхідних даних: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}
