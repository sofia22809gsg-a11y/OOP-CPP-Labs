#include <clocale>
#include <cstddef>
#include <iostream>
#include <map>
#include <string>
#include <utility>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

using namespace std;

class Book {
    string author; 
    string title;  
    int year;

public:
    Book(string a = "", string t = "", int y = 0)
        : author(a), title(t), year(y) {
    }

    string getAuthor() const { return author; }
    string getTitle() const { return title; }
    int getYear() const { return year; }

    friend bool operator==(const Book& b1, const Book& b2) {
        return b1.author == b2.author &&
            b1.title == b2.title &&
            b1.year == b2.year;
    }

    friend bool operator<(const Book& b1, const Book& b2) {
        if (b1.author != b2.author) return b1.author < b2.author;
        if (b1.title != b2.title) return b1.title < b2.title;
        return b1.year < b2.year;
    }

    friend istream& operator>>(istream& is, Book& b) {
        if (!getline(is >> ws, b.author)) return is;
        if (!getline(is >> ws, b.title)) return is;
        is >> b.year;
        return is;
    }

    friend ostream& operator<<(ostream& os, const Book& b) {
        os << b.author << " | \"" << b.title << "\" | " << b.year;
        return os;
    }
};

string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

bool readLine(const string& prompt, string& out) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) return false;
        line = trim(line);
        if (!line.empty()) {
            out = line;
            return true;
        }
        cout << "Помилка! Рядок не може бути порожнім.\n";
    }
}

bool readInt(const string& prompt, int& out) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) return false;
        line = trim(line);
        if (!line.empty()) {
            try {
                size_t pos = 0;
                int num = stoi(line, &pos);
                if (pos == line.size()) {
                    out = num;
                    return true;
                }
            }
            catch (...) {
            }
        }
        cout << "Помилка! Введіть коректне ціле число.\n";
    }
}

bool readBook(Book& book) {
    string author, title;
    int year = 0;

    if (!readLine("Автор (прізвище та ініціали): ", author)) return false;
    if (!readLine("Назва книги: ", title)) return false;

    while (true) {
        if (!readInt("Рік видання: ", year)) return false;
        if (year >= 1450 && year <= 2026) break;
        cout << "Помилка! Рік має бути в межах 1450-2026.\n";
    }

    book = Book(author, title, year);
    return true;
}

void addBook(multimap<string, Book>& catalog) {
    Book b;
    if (!readBook(b)) return;
    catalog.insert(make_pair(b.getAuthor(), b));
    cout << "Книгу додано. Всього в каталозі: " << catalog.size() << ".\n";
}

void removeBook(multimap<string, Book>& catalog) {
    if (catalog.empty()) {
        cout << "Каталог порожній.\n";
        return;
    }

    Book target;
    cout << "Введіть дані книги для списання:\n";
    if (!readBook(target)) return;

    auto range = catalog.equal_range(target.getAuthor());
    for (auto it = range.first; it != range.second; ++it) {
        if (it->second == target) {
            catalog.erase(it);
            cout << "Книгу успішно списано. Залишилось: " << catalog.size() << ".\n";
            return;
        }
    }
    cout << "Книгу не знайдено в каталозі.\n";
}

void findByAuthor(const multimap<string, Book>& catalog) {
    string author;
    if (!readLine("Введіть прізвище та ініціали автора: ", author)) return;

    auto range = catalog.equal_range(author);
    if (range.first == range.second) {
        cout << "Книг автора \"" << author << "\" не знайдено.\n";
        return;
    }

    cout << "Знайдені книги автора \"" << author << "\":\n";
    for (auto it = range.first; it != range.second; ++it) {
        cout << "  " << it->second << '\n';
    }
}

void findByYear(const multimap<string, Book>& catalog) {
    int year = 0;
    if (!readInt("Введіть рік видання: ", year)) return;

    bool found = false;
    for (auto it = catalog.begin(); it != catalog.end(); ++it) {
        if (it->second.getYear() == year) {
            if (!found) {
                cout << "Книги " << year << " року видання:\n";
                found = true;
            }
            cout << "  " << it->second << '\n';
        }
    }
    if (!found) {
        cout << "Книг " << year << " року видання не знайдено.\n";
    }
}

void printAll(const multimap<string, Book>& catalog) {
    if (catalog.empty()) {
        cout << "Каталог порожній.\n";
        return;
    }

    cout << "Каталог бібліотеки (" << catalog.size() << "):\n";
    int index = 1;
    for (auto it = catalog.begin(); it != catalog.end(); ++it, ++index) {
        cout << index << ". " << it->second << '\n';
    }
}

int main() {
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Ukrainian");
#endif

    multimap<string, Book> catalog;
    int choice = -1;

    while (true) {
        cout << "\n=== ОБЛІК КНИГ БІБЛІОТЕКИ ===\n"
            << "1. Додати нову книгу\n"
            << "2. Видалити (списати) книгу\n"
            << "3. Пошук за автором\n"
            << "4. Пошук за роком видання\n"
            << "5. Показати всі книги\n"
            << "0. Вихід\n";

        if (!readInt("Ваш вибір: ", choice)) break;
        if (choice == 0) {
            cout << "Роботу завершено.\n";
            break;
        }

        switch (choice) {
        case 1:
            addBook(catalog);
            break;
        case 2:
            removeBook(catalog);
            break;
        case 3:
            findByAuthor(catalog);
            break;
        case 4:
            findByYear(catalog);
            break;
        case 5:
            printAll(catalog);
            break;
        default:
            cout << "Невірний пункт меню.\n";
        }
    }

    return 0;
}
