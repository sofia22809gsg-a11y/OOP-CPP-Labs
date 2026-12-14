#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

#ifdef _WIN32
#include <windows.h>
#endif

class Computer {
protected:
    std::string model;
    double price;

public:
   
    Computer() : model("Невідома модель"), price(0.0) {
        std::cout << "[Конструктор Computer за замовчуванням] Модель: " << model << "\n";
    }

    Computer(const std::string& model, double price)
        : model(model), price(price >= 0.0 ? price : 0.0) {
        std::cout << "[Конструктор Computer] Створено модель: " << this->model << "\n";
    }

    virtual ~Computer() {
        std::cout << "[Деструктор Computer] Знищено модель: " << model << "\n";
    }

    void setModel(const std::string& model) {
        this->model = model;
    }

    std::string getModel() const {
        return model;
    }

    void setPrice(double price) {
        if (price >= 0.0) {
            this->price = price;
        }
    }

    double getPrice() const {
        return price;
    }

    void applyDiscount(double percent) {
        if (percent > 0.0 && percent <= 100.0) {
            price -= price * (percent / 100.0);
        }
    }

    virtual void display() const {
        std::cout << "Комп'ютер: " << model
            << " | Ціна: " << std::fixed << std::setprecision(2) << price << " грн\n";
    }

    virtual void writeToFile(std::ofstream& outFile) const {
        if (outFile.is_open()) {
            outFile << "Тип об'єкта: Комп'ютер (базовий)\n"
                << "Модель: " << model << "\n"
                << "Ціна: " << std::fixed << std::setprecision(2) << price << " грн\n"
                << "----------------------------------------\n";
        }
    }
};

class Processor : public Computer {
private:
    std::string brand;
    double clockSpeed; 

public:
    Processor() : Computer(), brand("Невідомий процесор"), clockSpeed(0.0) {
        std::cout << "  [Конструктор Processor за замовчуванням]\n";
    }

    Processor(const std::string& model, double price,
        const std::string& brand, double clockSpeed)
        : Computer(model, price), brand(brand), clockSpeed(clockSpeed > 0.0 ? clockSpeed : 0.0) {
        std::cout << "  [Конструктор Processor] Марка процесора: " << this->brand << "\n";
    }

    ~Processor() override {
        std::cout << "  [Деструктор Processor] Знищено процесор: " << brand << "\n";
    }

    void setBrand(const std::string& brand) {
        this->brand = brand;
    }

    std::string getBrand() const {
        return brand;
    }

    void setClockSpeed(double clockSpeed) {
        if (clockSpeed > 0.0) {
            this->clockSpeed = clockSpeed;
        }
    }

    double getClockSpeed() const {
        return clockSpeed;
    }

    void display() const override {
        Computer::display();
        std::cout << "  -> Процесор: " << brand
            << " | Тактова частота: " << std::fixed << std::setprecision(2)
            << clockSpeed << " ГГц\n";
    }

    void writeToFile(std::ofstream& outFile) const override {
        if (outFile.is_open()) {
            outFile << "Тип об'єкта: Комп'ютер із процесором\n"
                << "Модель: " << model << "\n"
                << "Ціна: " << std::fixed << std::setprecision(2) << price << " грн\n"
                << "Марка процесора: " << brand << "\n"
                << "Тактова частота: " << clockSpeed << " ГГц\n"
                << "----------------------------------------\n";
        }
    }
};

class HardDrive : public Computer {
private:
    int capacity;

public:
    HardDrive() : Computer(), capacity(0) {
        std::cout << "  [Конструктор HardDrive за замовчуванням]\n";
    }

    HardDrive(const std::string& model, double price, int capacity)
        : Computer(model, price), capacity(capacity > 0 ? capacity : 0) {
        std::cout << "  [Конструктор HardDrive] Обсяг накопичувача: " << this->capacity << " Гбайт\n";
    }

    ~HardDrive() override {
        std::cout << "  [Деструктор HardDrive] Знищено жорсткий диск обсягом " << capacity << " Гбайт\n";
    }

    void setCapacity(int capacity) {
        if (capacity > 0) {
            this->capacity = capacity;
        }
    }

    int getCapacity() const {
        return capacity;
    }

    void display() const override {
        Computer::display();
        std::cout << "  -> Жорсткий диск: " << capacity << " Гбайт\n";
    }

    void writeToFile(std::ofstream& outFile) const override {
        if (outFile.is_open()) {
            outFile << "Тип об'єкта: Комп'ютер із жорстким диском\n"
                << "Модель: " << model << "\n"
                << "Ціна: " << std::fixed << std::setprecision(2) << price << " грн\n"
                << "Обсяг жорсткого диска: " << capacity << " Гбайт\n"
                << "----------------------------------------\n";
        }
    }
};


int main() {
    
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::cout << "=== СТВОРЕННЯ ОБ'ЄКТІВ (КОМПЛЕКТ 1: ОФІСНІ ПК) ===\n";
    Computer comp1("Lenovo IdeaCentre 3", 18500.0);
    Processor proc1("ASUS ExpertCenter D5", 24200.0, "Intel Core i5-13400", 2.5);
    HardDrive hdd1("HP ProDesk 400", 21900.0, 512);

    std::cout << "\n=== СТВОРЕННЯ ОБ'ЄКТІВ (КОМПЛЕКТ 2: РОБОЧІ СТАНЦІЇ) ===\n";
    Computer comp2("Apple Mac Studio", 84999.0);
    Processor proc2("Dell Precision 3660", 67500.0, "Intel Core i7-13700K", 3.4);
    HardDrive hdd2("Acer Predator Orion 5000", 72300.0, 2048);

    proc1.applyDiscount(10.0);
    hdd2.applyDiscount(5.0);

    std::vector<Computer*> catalog = { &comp1, &proc1, &hdd1, &comp2, &proc2, &hdd2 };

    std::cout << "\n=== ІНФОРМАЦІЯ ПРО ОБ'ЄКТИ В КОНСОЛІ ===\n";
    for (const auto* item : catalog) {
        item->display();
    }

    const std::string filename = "computers_info.txt";
    std::ofstream outFile(filename, std::ios::out | std::ios::trunc);
    if (!outFile.is_open()) {
        std::cerr << "Помилка: не вдалося відкрити файл для запису!\n";
        return 1;
    }

    outFile << "ЗВІТ ПРО КОНФІГУРАЦІЇ КОМП'ЮТЕРНОЇ ТЕХНІКИ\n"
        << "========================================\n";
    for (const auto* item : catalog) {
        item->writeToFile(outFile);
    }
    outFile.close();
    std::cout << "\n[Дані успішно записано у файл '" << filename << "']\n";

    std::ifstream inFile(filename, std::ios::in);
    if (!inFile.is_open()) {
        std::cerr << "Помилка: не вдалося відкрити файл для читання!\n";
        return 1;
    }

    std::cout << "\n=== ВМІСТ ФАЙЛУ " << filename << " ===\n";
    std::string line;
    while (std::getline(inFile, line)) {
        std::cout << line << "\n";
    }
    inFile.close();

    std::cout << "\n=== ЗАВЕРШЕННЯ ПРОГРАМИ (ВИКЛИК ДЕСТРУКТОРІВ) ===\n";
    return 0;
}
