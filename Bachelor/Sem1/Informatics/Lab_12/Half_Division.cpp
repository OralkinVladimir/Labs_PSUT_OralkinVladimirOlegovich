#include <iostream>
#include <cmath>
#include <clocale>
#include <iomanip>

using namespace std;

double f(double x)
{
    return sqrt(1.0 - 0.4 * x * x) - asin(x);
}

double g(double (*func)(double), double a, double b, double eps)
{
    double c = 0.0;
    int iter = 0;
    const int MAX_ITER = 200;

    cout << "\nМетод половинного деления: итерации\n";
    cout << "  Итерация   a            b            c            f(c)         |b-a|\n";

    while (fabs(b - a) >= eps && iter < MAX_ITER)
    {
        iter++;
        c = (a + b) / 2.0;

        cout << "  " << setw(8) << iter
             << "   " << setw(10) << fixed << setprecision(6) << a
             << "   " << setw(10) << b
             << "   " << setw(10) << c
             << "   " << setw(12) << func(c)
             << "   " << setw(12) << fabs(b - a) << endl;

        if (func(c) == 0.0)
        {
            a = b = c;
            break;
        }
        else if (func(a) * func(c) < 0.0)
        {
            b = c;
        }
        else
        {
            a = c;
        }
    }

    if (iter >= MAX_ITER)
        cout << "  Достигнут лимит итераций.\n";

    cout << "  Всего итераций: " << iter << endl;
    return (a + b) / 2.0;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    const double a = 0.0;
    const double b = 1.0;
    const double eps = 1e-6;
    const double exact = 0.7672;

    cout << "Метод половинного деления. Вариант 19\n";
    cout << "Уравнение: sqrt(1 - 0.4*x^2) - arcsin(x) = 0\n";
    cout << "Отрезок: [" << a << "; " << b << "], eps = " << eps << "\n";

    if (f(a) * f(b) >= 0)
    {
        cout << "Ошибка: на отрезке нет смены знака функции.\n";
        return 1;
    }

    double root = g(&f, a, b, eps);

    cout << "\nНайденный корень: " << fixed << setprecision(6) << root << "\n";
    cout << "Точное значение:  " << exact << "\n";
    cout << "Погрешность:      " << fabs(root - exact) << "\n";

    return 0;
}