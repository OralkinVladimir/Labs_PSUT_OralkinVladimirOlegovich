#include <iostream>
#include <string>
#include <clocale>

using namespace std;

struct Employee {
    string fullName;
    int daysWorked;
    double dailyRate;
    double bonus;

    [[nodiscard]] double calculateSalary() const {
        return daysWorked * dailyRate + bonus;
    }
};

template <typename T>
T readNonNegative(const string& prompt) {
    T value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= 0) return value;
        cout << "[Ошибка] Введите неотрицательное число.\n";
        cin.clear();
        cin.ignore(cin.rdbuf()->in_avail(), '\n');
    }
}

string readFullName(const string& prompt) {
    string value;
    cout << prompt;
    cin.ignore(cin.rdbuf()->in_avail(), '\n');
    getline(cin, value);
    return value;
}

int main() {
    setlocale(LC_ALL, ".UTF8");

    cout << "Расчет заработной платы\n\n";

    Employee emp{
        readFullName("ФИО работника: "),
        readNonNegative<int>("Отработанные дни: "),
        readNonNegative<double>("Оплата за день: "),
        readNonNegative<double>("Премия: ")
    };

    const double salary = emp.calculateSalary();

    cout << "\nФИО            : " << emp.fullName << "\n";
    cout << "Дни            : " << emp.daysWorked << "\n";
    cout << "Оплата за день : " << emp.dailyRate << "\n";
    cout << "Премия         : " << emp.bonus << "\n";
    cout << "ИТОГО          : " << salary << " у.е.\n";

    return 0;
}