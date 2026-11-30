#include <iostream>
#include <cstdio>
#include <cstring>
#include <string>
#include <clocale>

using namespace std;

// Структура с массивами char (для бинарного файла)
struct Film {
    char title[60];
    char director[60];
    char country[60];
    float profit;
};

// Ввод с надежной конвертацией из string в char[]
void input(Film &f) {
    string s;
    
    cout << "  Название: ";
    cin >> s;
    strncpy(f.title, s.c_str(), 59);
    f.title[59] = '\0';

    cout << "  Режиссер: ";
    cin >> s;
    strncpy(f.director, s.c_str(), 59);
    f.director[59] = '\0';

    cout << "  Страна: ";
    cin >> s;
    strncpy(f.country, s.c_str(), 59);
    f.country[59] = '\0';

    cout << "  Прибыль: ";
    cin >> f.profit;
}

// Создание файла
void create(const char *name) {
    FILE *f = fopen(name, "wb");
    if (!f) { perror(name); return; }
    
    int n;
    cout << "Сколько фильмов ввести (не менее 5): ";
    cin >> n;
    
    for (int i = 0; i < n; i++) {
        cout << "\nФильм #" << i + 1 << ":" << endl;
        Film x;
        input(x);
        fwrite(&x, sizeof(Film), 1, f);
    }
    fclose(f);
}

// Печать файла
void print(const char *name) {
    FILE *f = fopen(name, "rb");
    if (!f) { perror(name); return; }
    
    Film x;
    int i = 1;
    while (fread(&x, sizeof(Film), 1, f) == 1) {
        cout << i++ << ". " << x.title << " | " << x.director 
             << " | " << x.country << " | " << x.profit << endl;
    }
    fclose(f);
}

// Удаление 2 последних записей
void del(const char *name) {
    FILE *f = fopen(name, "rb");
    FILE *t = fopen("tmp", "wb");
    if (!f || !t) { perror("error"); return; }

    fseek(f, 0, SEEK_END);
    int total = ftell(f) / sizeof(Film);
    fseek(f, 0, SEEK_SET);

    Film x;
    for (int i = 0; i < total - 2; i++) {
        fread(&x, sizeof(Film), 1, f);
        fwrite(&x, sizeof(Film), 1, t);
    }
    fclose(f); fclose(t);
    remove(name); 
    rename("tmp", name);
}

// Добавление после указанного названия
void add(const char *name) {
    FILE *f = fopen(name, "rb");
    FILE *t = fopen("tmp", "wb");
    if (!f || !t) { perror("error"); return; }

    string target;
    cout << "После какого фильма добавить: ";
    cin >> target;

    Film x;
    bool found = false;
    
    while (fread(&x, sizeof(Film), 1, f) == 1) {
        fwrite(&x, sizeof(Film), 1, t);
        
        if (!found && target == x.title) {
            found = true;
            cout << "\n--- Введите данные нового фильма ---" << endl;
            Film y;
            input(y);
            fwrite(&y, sizeof(Film), 1, t);
        }
    }
    fclose(f); fclose(t);
    
    if (found) {
        remove(name); 
        rename("tmp", name);
        cout << "Добавлено успешно!" << endl;
    } else {
        remove("tmp"); 
        cout << "Фильм с таким названием не найден!" << endl;
    }
}

int main() {
    setlocale(LC_ALL, ".UTF8"); 

    // 1. Создание
    create("f.dat");
    
    cout << "\n=== Исходный файл ===" << endl;
    print("f.dat");

    // 2. Удаление
    del("f.dat");
    cout << "\n=== После удаления ===" << endl;
    print("f.dat");

    // 3. Добавление
    cout << endl;
    add("f.dat");
    
    cout << "\n=== Итоговый файл ===" << endl;
    print("f.dat");

    return 0;
}