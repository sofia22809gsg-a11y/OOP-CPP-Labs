// OOP C++ Lab 1.1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <iostream>
#include <cmath>
#include <iomanip>

class Calculator
{
private:
    double x;
    double y;
    double z;

public:
    Calculator(double xVal, double yVal, double zVal)
        : x(xVal), y(yVal), z(zVal) {
    }

    void setX(double newX)
    {
        x = newX;
    }

    double calculateB() const
    {
        double tg_part = std::tan(std::pow(std::fabs(x), 0.3));
        double numerator = std::pow(x, 2) + std::pow(z, 2) / std::pow(tg_part, 2);
        double denominator = 3.0 + x + std::pow(y, 2) / 2.0 + std::pow(z, 3) / 6.0;
        double ln_part = std::log(std::pow(std::fabs(y / z), 1.0 / 3.0));

        return (numerator / denominator) + std::pow(std::fabs(ln_part), 0.3);
    }

    double calculateA(double b) const
    {
        double numerator = 2.0 * std::cos(std::pow(std::fabs(x), 1.0 / 3.0)) - std::pow(x, 2) / 6.0;
        double denominator = (z / b) + std::pow(std::sin(std::pow(y + z, 3)), 2);
        double ln_part = std::log(std::pow(std::fabs(z), 0.6));

        return (numerator / denominator) + std::pow(ln_part, 2);
    }
};

int main()
{
    double x = 0.48;
    double y = 0.47;
    double z = -1.32;

    Calculator calc(x, y, z);

    double b = calc.calculateB();
    double a = calc.calculateA(b);

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "Task 1:\n";
    std::cout << "b = " << b << "\n";
    std::cout << "a = " << a << "\n\n";

    std::cout << "Task 2:\n";
    std::cout << std::setw(6) << "x" << " | "
        << std::setw(12) << "b" << " | "
        << std::setw(12) << "a" << "\n";
    std::cout << "------------------------------------\n";

    for (x = -1.0; x <= 1.0 + 1e-9; x += 0.2)
    {
        if (std::fabs(x) < 1e-9)
        {
            x = 0.0;
        }

        calc.setX(x);
        double b = calc.calculateB();
        double a = calc.calculateA(b);

        std::cout << std::setw(6) << std::setprecision(1) << x << " | ";

        if (std::isnan(b) || std::isinf(b) || std::isnan(a) || std::isinf(a))
        {
            std::cout << std::setw(12) << "undefined" << " | "
                << std::setw(12) << "undefined" << "\n";
        }
        else
        {
            std::cout << std::setprecision(4)
                << std::setw(12) << b << " | "
                << std::setw(12) << a << "\n";
        }
    }

    return 0;
}