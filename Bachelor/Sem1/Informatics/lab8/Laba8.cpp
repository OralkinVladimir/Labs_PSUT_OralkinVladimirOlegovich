#include <iostream>
#include <fstream>
#include <string>
#include <windows.h> // Для правильной кодировки Windows
#include <cstdio>    // Для remove и rename

using namespace std;

struct Film {
    string title;
    string director;
    string country;
    float profit;
};

// Ввод одной структуры
void inputFilm(Film &f) {
    cout << "  Название: ";
    cin >> f.title;    // Вводите без пробелов
    cout << "  Режиссер: ";
    cin >> f.director;
    cout << "  Страна: ";
    cin >> f.country;
    cout << "  Прибыль: ";
    cin >> f.profit;
}

// 1. Формирование файла (сохраняем как текст)
void createFile(const char *filename) {
    ofstream f(filename);
    if (!f) { cout << "Ошибка файла!" << endl; return; }

    int n;
    cout << "Сколько фильмов ввести (не менее 5): ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "\nФильм #" << i + 1 << ":" << endl;
        Film temp;
        inputFilm(temp);
        // Записываем через пробел, в конце строки Enter
        f << temp.title << " " << temp.director << " " 
          << temp.country << " " << temp.profit << "\n"; 
    }
    f.close();
}

// 2. Печать файла
void printFile(const char *filename) {
    ifstream f(filename);
    if (!f) { cout << "Ошибка файла!" << endl; return; }

    Film temp;
    int i = 1;
    // Читаем пока удается
    while (f >> temp.title >> temp.director >> temp.country >> temp.profit) {
        cout << i++ << ". " << temp.title << " | " << temp.director 
             << " | " << temp.country << " | " << temp.profit << endl;
    }
    f.close();
}

// 3. Удаление 2 последних элементов
void deleteLast(const char *filename) {
    ifstream f(filename);
    ofstream tmp("temp.txt");
    if (!f || !tmp) { cout << "Ошибка файла!" << endl; return; }

    Film temp;
    Film arr[100]; // Временный массив для хранения
    int count = 0;

    // Считываем весь файл в массив
    while (f >> temp.title >> temp.director >> temp.country >> temp.profit) {
        arr[count++] = temp;
    }

    if (count < 2) {
        cout << "В файле слишком мало записей для удаления." << endl;
    } else {
        // Записываем обратно все, кроме 2 последних
        for (int i = 0; i < count - 2; i++) {
            tmp << arr[i].title << " " << arr[i].director << " " 
                << arr[i].country << " " << arr[i].profit << "\n";
        }
    }
    f.close();
    tmp.close();
    
    remove(filename);
    rename("temp.txt", filename);
}

// 4. Добавление элемента после заданного
void addAfter(const char *filename) {
    string target;
    cout << "После какого фильма добавить: ";
    cin >> target;

    ifstream f(filename);
    ofstream tmp("temp.txt");
    if (!f || !tmp) { cout << "Ошибка файла!" << endl; return; }

    Film temp;
    bool found = false;

    while (f >> temp.title >> temp.director >> temp.country >> temp.profit) {
        tmp << temp.title << " " << temp.director << " " 
            << temp.country << " " << temp.profit << "\n";
        
        if (!found && temp.title == target) {
            found = true;
            cout << "\n--- Введите данные нового фильма ---" << endl;
            Film newFilm;
            inputFilm(newFilm);
            tmp << newFilm.title << " " << newFilm.director << " " 
                << newFilm.country << " " << newFilm.profit << "\n";
        }
    }
    f.close();
    tmp.close();

    if (found) {
        remove(filename);
        rename("temp.txt", filename);
        cout << "Добавлено успешно!" << endl;
    } else {
        remove("temp.txt");
        cout << "Фильм с названием '" << target << "' не найден!" << endl;
    }
}

int main() {
    // Принудительно включаем русский язык в консоли Windows
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, ".UTF8");
    
    const char *file = "films.txt"; // Используем txt для текстового режима

    cout << "=== 1. СОЗДАНИЕ ФАЙЛА ===" << endl;
    createFile(file);

    cout << "\n=== 2. ИСХОДНЫЙ ФАЙЛ ===" << endl;
    printFile(file);

    cout << "\n=== 3. УДАЛЕНИЕ 2 ПОСЛЕДНИХ ===" << endl;
    deleteLast(file);
    printFile(file);

    cout << "\n=== 4. ДОБАВЛЕНИЕ ЭЛЕМЕНТА ===" << endl;
    addAfter(file);

    cout << "\n=== 5. ИТОГОВЫЙ ФАЙЛ ===" << endl;
    printFile(file);

    return 0;
}