#include <iostream>
#include <cmath>
#include <clocale>
#include <iomanip>

using namespace std;

// Преобразованная функция: x = sin(корень из (1 - 0.4 * x^2))
double phi(double x)
{
    return sin(sqrt(1.0 - 0.4 * x * x));
}

// Производная функции phi(x), считается приближённо
double dphi(double x)
{
    const double h = 1e-6;
    return (phi(x + h) - phi(x - h)) / (2 * h);
}

// Метод простых итераций
// Принимает указатель на функцию, границы отрезка и точность
double solve(double (*func)(double), double a, double b, double eps)
{
    // Начальное приближение — середина отрезка
    double x_prev = (a + b) / 2.0;
    double x_curr = 0.0;
    double diff = 0.0;
    int iter = 0;
    const int MAX_ITER = 1000;

    cout << "\n  Процесс итераций:\n";
    cout << "  Номер шага   Значение x     Разница с прошлым   Достигнута точность\n";

    do
    {
        iter++;
        x_curr = func(x_prev);
        diff = fabs(x_curr - x_prev);

        cout << "  " << setw(10) << iter
             << "   " << setw(10) << fixed << setprecision(6) << x_curr
             << "   " << setw(16) << diff
             << "   " << (diff < eps ? "да (стоп)" : "нет (продолжить)") << endl;

        x_prev = x_curr;

        if (iter >= MAX_ITER)
        {
            cout << "  Достигнут предел итераций!\n";
            break;
        }
    }
    while (diff >= eps);

    cout << "  Всего выполнено шагов: " << iter << endl;
    return x_curr;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    const double a = 0.0;
    const double b = 1.0;
    const double eps = 1e-6;
    const double exact = 0.7672;

    cout << "Метод простых итераций. Вариант 19\n";
    cout << "Уравнение: корень(1 - 0.4*x^2) - арксинус(x) = 0\n";
    cout << "Преобразование: x = синус(корень(1 - 0.4*x^2))\n";
    cout << "Отрезок: [" << a << "; " << b << "], точность = " << eps << "\n";

    // Проверка условия сходимости: модуль производной меньше 1
    double maxDeriv = 0.0;
    for (double x = a; x <= b; x += 0.01)
    {
        double d = fabs(dphi(x));
        if (d > maxDeriv)
            maxDeriv = d;
    }

    cout << "Максимальный модуль производной на [" << a << "; " << b << "] = "
         << fixed << setprecision(6) << maxDeriv << "\n";

    if (maxDeriv < 1.0)
        cout << "Условие сходимости выполнено.\n";
    else
        cout << "Условие сходимости НЕ выполнено.\n";

    // Вызов метода итераций с передачей функции через указатель
    double root = solve(&phi, a, b, eps);

    cout << "\nНайденный корень: " << fixed << setprecision(6) << root << "\n";
    cout << "Точное значение:  " << exact << "\n";
    cout << "Погрешность:      " << fabs(root - exact) << "\n";

    return 0;
}