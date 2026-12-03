#include <iostream>
#include <cmath>
#include <clocale>
#include <cstdlib> // для system()

using namespace std;

int main() {
    // Переключаем консоль Windows на UTF-8 и настраиваем локаль
    system("chcp 65001 > nul");
    setlocale(LC_ALL, ".UTF8");

    int N;
    
    // Запрашиваем размер
    cout << "Введите размер массива (нечетное число, например, 7, 11, 15): ";
    cin >> N;

    // Проверка на корректность ввода
    if (N % 2 == 0 || N < 3) {
        cout << "Ошибка! Размер должен быть нечетным и больше 2." << endl;
        return 1; // Завершаем программу с кодом ошибки
    }

    // Создаем двумерный массив (используем динамическую память, так как N вводится пользователем)
    int** arr = new int*[N];
    for (int i = 0; i < N; i++) {
        arr[i] = new int[N];
        for (int j = 0; j < N; j++) {
            arr[i][j] = 0; // Инициализируем нулями
        }
    }

    int center = N / 2;

    // Заполняем массив: 1 — контур ромба
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int distX = abs(i - center);
            int distY = abs(j - center);
            
            if (distX + distY == center) {
                arr[i][j] = 1;
            }
        }
    }

    // Вывод массива
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int distX = abs(i - center);
            int distY = abs(j - center);
            
            if (distX + distY < center) {
                cout << "  "; // Внутри ромба - пустота (два пробела для выравнивания)
            } else {
                cout << arr[i][j] << " "; // Снаружи и на контуре - числа
            }
        }
        cout << endl;
    }

    // Освобождаем память
    for (int i = 0; i < N; i++) {
        delete[] arr[i];
    }
    delete[] arr;

    return 0;
}