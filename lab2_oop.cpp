#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <Windows.h>

using namespace std;

class TimeController {
    int h, m, s;
public:
    TimeController(int h = 0, int m = 0, int s = 0) { set(h, m, s); }
    ~TimeController() {}

    void set(int h, int m, int s) {
        this->h = (h >= 0 && h < 24) ? h : 0;
        this->m = (m >= 0 && m < 60) ? m : 0;
        this->s = (s >= 0 && s < 60) ? s : 0;
    }

    string get() const {
        ostringstream out;
        out << setfill('0') << setw(2) << h << ":" << setw(2) << m << ":" << setw(2) << s;
        return out.str();
    }

    void show() const { cout << get(); }

    bool tick() {
        if (++s == 60) {
            s = 0;
            if (++m == 60) {
                m = 0;
                if (++h == 24) {
                    h = 0;
                    return true;
                }
            }
        }
        return false;
    }

    bool equals(const TimeController& o) const {
        return h == o.h && m == o.m && s == o.s;
    }
};

class DateController {
    int d, m, y;

    int daysInMonth(int month, int year) const {
        int days[] = { 31, (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)) ? 29 : 28,
                       31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
        return days[month - 1];
    }

public:
    DateController(int d = 1, int m = 1, int y = 2026) { set(d, m, y); }
    ~DateController() {}

    void set(int d, int m, int y) {
        this->y = (y >= 1900 && y <= 2100) ? y : 2026;
        this->m = (m >= 1 && m <= 12) ? m : 1;
        int maxD = daysInMonth(this->m, this->y);
        this->d = (d >= 1 && d <= maxD) ? d : 1;
    }

    string get() const {
        ostringstream out;
        out << setfill('0') << setw(2) << d << "." << setw(2) << m << "." << setw(4) << y;
        return out.str();
    }

    void show() const { cout << get(); }

    void nextDay() {
        if (++d > daysInMonth(m, y)) {
            d = 1;
            if (++m > 12) {
                m = 1;
                y++;
            }
        }
    }
};

class Screen {
    int brightness;
public:
    Screen(int b = 80) { set(b); }
    ~Screen() {}

    void set(int b) { brightness = (b >= 0 && b <= 100) ? b : 80; }
    int get() const { return brightness; }
    void show() const { cout << "Яскравість: " << brightness << "%\n"; }

    void display(const string& date, const string& time,
        const string& alarm, bool alarmOn) const {
        cout << "Дата: " << date << " | Час: " << time
            << " | Будильник: " << (alarmOn ? alarm : "вимкнено")
            << " | Екран: " << brightness << "%\n";
    }

    void alert(const string& time) const {
        cout << ">>> БУДИЛЬНИК! ДЗЕНЬ-ДЗЕНЬ! Час: " << time << " <<<\n";
    }
};

class DigitalClock {
    TimeController currentTime;
    DateController currentDate;
    TimeController alarmTime;
    Screen screen;
    bool alarmOn;

public:
    DigitalClock() : alarmOn(false) {}

    DigitalClock(int d, int mo, int y, int h, int mi, int s, int b = 80)
        : currentTime(h, mi, s), currentDate(d, mo, y), screen(b), alarmOn(false) {
    }

    ~DigitalClock() {}

    void set(int d, int mo, int y, int h, int mi, int s, int b = 80) {
        currentDate.set(d, mo, y);
        currentTime.set(h, mi, s);
        screen.set(b);
    }

    void setAlarm(int h, int m, int s) {
        alarmTime.set(h, m, s);
        alarmOn = true;
    }

    string get() const {
        return currentDate.get() + " " + currentTime.get();
    }

    void show() const {
        screen.display(currentDate.get(), currentTime.get(), alarmTime.get(), alarmOn);
    }

    void simulateAlarm(int seconds) {
        for (int i = 0; i < seconds; i++) {
            if (currentTime.tick()) currentDate.nextDay();
            cout << "  " << get() << "\n";
            if (alarmOn && currentTime.equals(alarmTime)) {
                screen.alert(currentTime.get());
                return;
            }
        }
        cout << "  Будильник не спрацював за " << seconds << " сек.\n";
    }
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n;
    cout << "Кількість годинників: ";
    cin >> n;
    if (n <= 0) n = 1;

    DigitalClock* clocks = new DigitalClock[n];

    for (int i = 0; i < n; i++) {
        int d, mo, y, h, mi, s, ah, am, as;
        cout << "\n--- Годинник #" << i + 1 << " ---\n";
        cout << "Дата (день місяць рік): ";
        cin >> d >> mo >> y;
        cout << "Поточний час (год хв сек): ";
        cin >> h >> mi >> s;
        cout << "Час будильника (год хв сек): ";
        cin >> ah >> am >> as;

        clocks[i].set(d, mo, y, h, mi, s);
        clocks[i].setAlarm(ah, am, as);
    }

    cout << "\n=== Стан годинників ===\n";
    for (int i = 0; i < n; i++) {
        cout << "#" << i + 1 << ": ";
        clocks[i].show();
    }

    cout << "\n=== Симуляція (5 сек) ===\n";
    for (int i = 0; i < n; i++) {
        cout << "Годинник #" << i + 1 << ":\n";
        clocks[i].simulateAlarm(5);
    }

    delete[] clocks;
    return 0;
}
