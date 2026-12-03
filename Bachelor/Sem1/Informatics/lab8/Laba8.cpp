#include <iostream>
#include <cstdio>
#include <cstring>
#include <windows.h> // Для корректной работы с кодировкой Windows
#include <clocale>

using namespace std;

struct Film {
    char title[50];
    char director[50];
    char country[50];
    float profit;
};

// Ввод одной структуры
void inputFilm(Film &f) {
    cout << "  Название: ";
    cin >> f.title;
    cout << "  Режиссер: ";
    cin >> f.director;
    cout << "  Страна: ";
    cin >> f.country;
    cout << "  Прибыль: ";
    cin >> f.profit;
}

// 1. Формирование файла (бинарный режим)
void createFile(const char *filename) {
    FILE *f = fopen(filename, "wb");
    if (!f) { perror("Ошибка файла"); return; }

    int n;
    cout << "Сколько фильмов ввести (не менее 5): ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "\nФильм #" << i + 1 << ":" << endl;
        Film temp;
        inputFilm(temp);
        fwrite(&temp, sizeof(Film), 1, f);
    }
    fclose(f);
}

// 2. Печать файла
void printFile(const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) { perror("Ошибка файла"); return; }

    Film temp;
    int i = 1;
    while (fread(&temp, sizeof(Film), 1, f) == 1) {
        cout << i++ << ". " << temp.title << " | " << temp.director 
             << " | " << temp.country << " | " << temp.profit << endl;
    }
    fclose(f);
}

// 3. Удаление 2 последних элементов
void deleteLast(const char *filename) {
    FILE *f = fopen(filename, "rb");
    FILE *tmp = fopen("temp.dat", "wb");
    if (!f || !tmp) { perror("Ошибка файла"); return; }

    fseek(f, 0, SEEK_END);
    int total = ftell(f) / sizeof(Film);
    fseek(f, 0, SEEK_SET);

    if (total < 2) {
        cout << "В файле слишком мало записей для удаления." << endl;
    } else {
        Film temp;
        for (int i = 0; i < total - 2; i++) {
            fread(&temp, sizeof(Film), 1, f);
            fwrite(&temp, sizeof(Film), 1, tmp);
        }
    }
    fclose(f);
    fclose(tmp);
    
    remove(filename);
    rename("temp.dat", filename);
}

// 4. Добавление элемента после заданного
void addAfter(const char *filename) {
    char target[50];
    cout << "После какого фильма добавить: ";
    cin >> target;

    FILE *f = fopen(filename, "rb");
    FILE *tmp = fopen("temp.dat", "wb");
    if (!f || !tmp) { perror("Ошибка файла"); return; }

    Film temp;
    bool found = false;

    while (fread(&temp, sizeof(Film), 1, f) == 1) {
        fwrite(&temp, sizeof(Film), 1, tmp);
        
        if (!found && strcmp(temp.title, target) == 0) {
            found = true;
            cout << "\n--- Введите данные нового фильма ---" << endl;
            Film newFilm;
            inputFilm(newFilm);
            fwrite(&newFilm, sizeof(Film), 1, tmp);
        }
    }
    fclose(f);
    fclose(tmp);

    if (found) {
        remove(filename);
        rename("temp.dat", filename);
        cout << "Добавлено успешно!" << endl;
    } else {
        remove("temp.dat");
        cout << "Фильм с названием '" << target << "' не найден!" << endl;
    }
}

int main() {
    system("chcp 65001 > nul"); 
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, ".UTF8");
    
    const char *file = "films.dat";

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