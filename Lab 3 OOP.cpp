#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <windows.h>

using namespace std;

class Medicine {
private:
    string name;
    int quantity;
    double price;
    bool isInit; 

public:
    Medicine() : name(""), quantity(0), price(0.0), isInit(false) {}

    Medicine(const string& n, int q, double p) : name(n), quantity(0), price(0.0), isInit(false) {
        setQuantity(q);
        setPrice(p);
    }

    void setQuantity(int q) {
        if (q < 0) throw invalid_argument("Кількість не може бути від'ємною!");
        quantity = q;
        isInit = true;
    }

    void setPrice(double p) {
        if (p < 0) throw invalid_argument("Вартість не може бути від'ємною!");
        price = p;
        isInit = true;
    }

    string getName() const { return name; }

    int getQuantity() const {
        if (!isInit) throw logic_error("Спроба читання неініціалізованої кількості!");
        return quantity;
    }

    double getPrice() const {
        if (!isInit) throw logic_error("Спроба читання неініціалізованої вартості!");
        return price;
    }

    double prescriptionCost(int units) const {
        if (units <= 0 || units > getQuantity())
            throw invalid_argument("Некоректна кількість одиниць у рецепті!");
        return units * getPrice();
    }

    double prescriptionCost(int units, double discountPercent) const {
        if (discountPercent < 0 || discountPercent > 100)
            throw invalid_argument("Знижка має бути від 0 до 100%!");
        return prescriptionCost(units) * (1.0 - discountPercent / 100.0);
    }

    Medicine& operator+=(int addQty) {
        setQuantity(getQuantity() + addQty);
        return *this;
    }

    Medicine& operator-=(int subQty) {
        setQuantity(getQuantity() - subQty);
        return *this;
    }

    Medicine operator+(double addPrice) const {
        Medicine temp = *this;
        temp.setPrice(getPrice() + addPrice);
        return temp;
    }

    Medicine operator-(double subPrice) const {
        Medicine temp = *this;
        temp.setPrice(getPrice() - subPrice);
        return temp;
    }

    static void search(const vector<Medicine>& list, const string& queryName) {
        cout << "Пошук за назвою \"" << queryName << "\":\n";
        for (size_t i = 0; i < list.size(); ++i)
            if (list[i].name.find(queryName) != string::npos) list[i].print();
    }

    static void search(const vector<Medicine>& list, double maxPrice) {
        cout << "Пошук за ціною <= " << maxPrice << " грн:\n";
        for (size_t i = 0; i < list.size(); ++i)
            if (list[i].getPrice() <= maxPrice) list[i].print();
    }

    static void search(const vector<Medicine>& list, int minQty) {
        cout << "Пошук за залишком >= " << minQty << " од.:\n";
        for (size_t i = 0; i < list.size(); ++i)
            if (list[i].getQuantity() >= minQty) list[i].print();
    }

    void print() const {
        cout << "  " << name << " | К-сть: " << getQuantity()
            << " од. | Ціна: " << getPrice() << " грн\n";
    }
};

void testDataset(const string& title, vector<Medicine>& meds) {
    cout << "\n=== " << title << " ===\n";
    for (size_t i = 0; i < meds.size(); ++i) meds[i].print();

    meds[0] += 10;
    meds[1] -= 5;
    Medicine mPlus = meds[2] + 20.0;
    Medicine mMinus = meds[0] - 15.5;

    cout << "Після змін: " << meds[0].getName() << " (" << meds[0].getQuantity() << " од.), "
        << mPlus.getName() << " (" << mPlus.getPrice() << " грн), "
        << mMinus.getName() << " (" << mMinus.getPrice() << " грн)\n";

    cout << "Рецепт (2 од. " << meds[0].getName() << "): " << meds[0].prescriptionCost(2) << " грн\n";
    cout << "Пільговий рецепт -25%: " << meds[0].prescriptionCost(2, 25.0) << " грн\n";

    Medicine::search(meds, "Форте");
    Medicine::search(meds, 150.0);
    Medicine::search(meds, 30);
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    vector<Medicine> set1;
    set1.push_back(Medicine("Нурофен Форте", 40, 145.5));
    set1.push_back(Medicine("Амоксиклав", 20, 310.0));
    set1.push_back(Medicine("Лоратадин", 50, 68.0));
    testDataset("Комплект даних №1", set1);

    vector<Medicine> set2;
    set2.push_back(Medicine("Кардіомагніл Форте", 35, 138.0));
    set2.push_back(Medicine("Корвалол", 60, 92.0));
    set2.push_back(Medicine("Амізон", 15, 215.0));
    testDataset("Комплект даних №2", set2);

    cout << "\n=== Тест винятків (try / catch) ===\n";
    try {
        Medicine emptyMed;
        cout << emptyMed.getPrice();
    }
    catch (const exception& e) {
        cout << "Виняток 1: " << e.what() << "\n";
    }

    try {
        Medicine badMed("Тест", 10, -50.0); 
    }
    catch (const exception& e) {
        cout << "Виняток 2: " << e.what() << "\n";
    }

    try {
        set2[2] -= 100;
    }
    catch (const exception& e) {
        cout << "Виняток 3: " << e.what() << "\n";
    }

    return 0;
}
