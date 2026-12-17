#include <iostream>
#include <string>
#include <clocale>

using namespace std;

struct Advertising {
    long long totalAdsShown;
    double clickThroughRate;
    double avgEarningsPerClick;

    [[nodiscard]] double calculateTotalIncome() const {
        return static_cast<double>(totalAdsShown)
             * (clickThroughRate / 100.0)
             * avgEarningsPerClick;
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

int main() {
    setlocale(LC_ALL, ".UTF8");

    cout << "Расчет дохода от рекламы на веб-сайте\n\n";

    Advertising ad{
        readNonNegative<long long>("Количество показов: "),
        readNonNegative<double>("Процент кликов (CTR, %): "),
        readNonNegative<double>("Доход за клик: ")
    };

    const double income = ad.calculateTotalIncome();

    cout << "\nПоказов       : " << ad.totalAdsShown << "\n";
    cout << "CTR           : " << ad.clickThroughRate << " %\n";
    cout << "Доход за клик : " << ad.avgEarningsPerClick << "\n";
    cout << "ИТОГО         : " << income << " у.е.\n";

    return 0;
}