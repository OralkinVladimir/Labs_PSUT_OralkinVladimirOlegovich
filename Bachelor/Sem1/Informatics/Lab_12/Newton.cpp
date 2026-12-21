#include <iostream>
#include <cmath>
#include <clocale>
#include <iomanip>

using namespace std;

// Исходная функция f(x) = sqrt(1 - 0.4*x^2) - arcsin(x)
double f(double x)
{
    return sqrt(1.0 - 0.4 * x * x) - asin(x);
}

// Первая производная f'(x)
double df(double x)
{
    return (-0.4 * x) / sqrt(1.0 - 0.4 * x * x) - 1.0 / sqrt(1.0 - x * x);
}

// Метод Ньютона с передачей функции и производной через указатели
double newton(double (*func)(double), double (*deriv)(double),
              double a, double b, double eps)
{
    // Начальное приближение ближе к правому корню, но строго < 1
    double x_prev = 0.7;   // или (a+b)/2 = 0.5, но 0.7 надёжнее
    double x_curr = 0.0;
    double diff = 0.0;
    int iter = 0;
    const int MAX_ITER = 100;

    cout << "\nМетод Ньютона: итерации\n";
    cout << "  Итерация   x_n            f(x_n)         |x_n - x_{n-1}|\n";

    do
    {
        iter++;

        // Защита от выхода за область определения
        if (x_prev >= 1.0 || x_prev <= -1.0)
        {
            cout << "  Ошибка: x вышел за область определения [-1; 1].\n";
            return x_prev;
        }

        double d = deriv(x_prev);

        // Защита от деления на ноль
        if (fabs(d) < 1e-12)
        {
            cout << "  Ошибка: производная близка к нулю (x = " << x_prev << ").\n";
            return x_prev;
        }

        x_curr = x_prev - func(x_prev) / d;
        diff = fabs(x_curr - x_prev);

        cout << "  " << setw(8) << iter
             << "   " << setw(10) << fixed << setprecision(6) << x_curr
             << "   " << setw(12) << func(x_curr)
             << "   " << setw(14) << diff << endl;

        x_prev = x_curr;

        if (iter >= MAX_ITER)
        {
            cout << "  Достигнут лимит итераций. Метод не сошёлся.\n";
            break;
        }
    }
    while (diff >= eps);

    return x_curr;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    const double a = 0.0;
    const double b = 1.0;
    const double eps = 1e-6;
    const double exact = 0.7672;

    cout << "Метод Ньютона. Вариант 19\n";
    cout << "Уравнение: sqrt(1 - 0.4*x^2) - arcsin(x) = 0\n";
    cout << "Отрезок: [" << a << "; " << b << "]\n";
    cout << "Точность eps = " << eps << "\n";
    cout << "Точное значение: " << exact << "\n";

    // Передача адресов функции и производной через указатели
    double root = newton(&f, &df, a, b, eps);

    cout << "\nНайденный корень: " << fixed << setprecision(6) << root << "\n";
    cout << "Точное значение:  " << exact << "\n";
    cout << "Погрешность:      " << fabs(root - exact) << "\n";

    return 0;
}