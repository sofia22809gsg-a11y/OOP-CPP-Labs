#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

class ArrayProcessor {
private:
    std::vector<double> data_;

public:
    explicit ArrayProcessor(const std::vector<double>& data)
        : data_(data) {
    }

    bool isEmpty() const {
        return data_.empty();
    }

    bool findMax(double& maxValue, std::size_t& maxIndex) const {
        if (data_.empty()) {
            return false;
        }
        auto maxIt = std::max_element(data_.begin(), data_.end());
        maxValue = *maxIt;
        maxIndex = static_cast<std::size_t>(std::distance(data_.begin(), maxIt));
        return true;
    }

    bool sumBeforeLastPositive(double& sum, std::size_t& lastPosIndex) const {
        auto rit = std::find_if(data_.rbegin(), data_.rend(),
            [](double x) { return x > 0.0; });
        if (rit == data_.rend()) {
            sum = 0.0;
            lastPosIndex = 0;
            return false;
        }
        auto lastPosIt = rit.base() - 1;
        lastPosIndex = static_cast<std::size_t>(std::distance(data_.begin(), lastPosIt));
        sum = std::accumulate(data_.begin(), lastPosIt, 0.0);
        return true;
    }

    std::size_t compressByAbsInterval(double a, double b) {
        if (a > b) {
            throw std::invalid_argument(
                "Ліва межа інтервалу a не може бути більшою за праву межу b.");
        }
        auto newEnd = std::remove_if(data_.begin(), data_.end(),
            [a, b](double x) {
                double absVal = std::fabs(x);
                return absVal >= a && absVal <= b;
            });
        std::size_t removedCount = static_cast<std::size_t>(std::distance(newEnd, data_.end()));
        std::fill(newEnd, data_.end(), 0.0);
        return removedCount;
    }

    void print(const std::string& title) const {
        std::cout << title << ": ";
        std::for_each(data_.begin(), data_.end(), [](double x) {
            std::cout << x << " ";
            });
        std::cout << "\n";
    }

    const std::vector<double>& getData() const {
        return data_;
    }
};

int main() {
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif

    int n = 0;
    std::cout << "Введіть кількість елементів масиву n (> 0): ";
    while (!(std::cin >> n) || n <= 0) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Помилка! Введіть додатнє ціле число n: ";
    }

    std::vector<double> arr(static_cast<std::size_t>(n));
    std::cout << "Введіть " << n << " елементів масиву (через пробіл або Enter):\n";
    for (int i = 0; i < n; ++i) {
        while (!(std::cin >> arr[static_cast<std::size_t>(i)])) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Некоректне значення. Повторіть введення елемента [" << i << "]: ";
        }
    }

    double a = 0.0;
    double b = 0.0;
    std::cout << "Введіть межі інтервалу [a, b] (спочатку a, потім b, де a <= b): ";
    while (!(std::cin >> a >> b) || a > b) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Помилка! Введіть два числа так, щоб a <= b: ";
    }

    ArrayProcessor processor(arr);
    std::cout << "\n";
    processor.print("Початковий масив");

    double maxVal = 0.0;
    std::size_t maxIdx = 0;
    if (processor.findMax(maxVal, maxIdx)) {
        std::cout << "Максимальний елемент: " << maxVal
            << " (індекс " << maxIdx << ", позиція " << (maxIdx + 1) << ")\n";
    }

    double sum = 0.0;
    std::size_t lastPosIdx = 0;
    if (processor.sumBeforeLastPositive(sum, lastPosIdx)) {
        std::cout << "Останній додатній елемент: " << processor.getData()[lastPosIdx]
            << " (індекс " << lastPosIdx << ")\n";
        std::cout << "Сума елементів до останнього додатнього: " << sum << "\n";
    }
    else {
        std::cout << "У масиві немає додатніх елементів — суму до останнього додатнього не визначено.\n";
    }

    try {
        std::size_t removed = processor.compressByAbsInterval(a, b);
        std::cout << "Видалено елементів із |x| в [" << a << ", " << b << "]: " << removed << "\n";
        processor.print("Стиснутий масив");
    }
    catch (const std::invalid_argument& ex) {
        std::cout << "Помилка: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
