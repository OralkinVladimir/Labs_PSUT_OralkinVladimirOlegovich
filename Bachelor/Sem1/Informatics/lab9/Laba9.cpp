#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <cctype>

using namespace std;

// Функция для проверки, является ли символ согласной буквой (русской или английской)
bool isConsonant(char c) {
    string vowels = "aeiouyAEIOUYаеёиоуыэюяАЕЁИОУЫЭЮЯ";
    if (isalpha(c)) {
        return vowels.find(c) == string::npos;
    }
    return false;
}

int main() {
    setlocale(LC_ALL, ".UTF8");
    
    string filename1 = "F1.txt";
    string filename2 = "F2.txt";

    // 1. Создание и заполнение файла F1 (не менее 10 строк)
    ofstream f1_out(filename1);
    if (!f1_out.is_open()) {
        cerr << "Ошибка создания файла F1!" << endl;
        return 1;
    }
    
    vector<string> lines = {
        "Hello world this is test",
        "Apple is a fruit",
        "C++ programming language",
        "Hello everyone",
        "Sun shines brightly",
        "Hello is a greeting",
        "Cats and dogs",
        "Programming is fun",
        "Hello",
        "Final line of text",
        "Another line here"
    };
    
    for (const auto& line : lines) {
        f1_out << line << endl;
    }
    f1_out.close();
    cout << "Файл F1 успешно создан и заполнен." << endl;

    // 2. Копирование строк из F1 в F2
    ifstream f1_in(filename1);
    ofstream f2_out(filename2);
    
    if (!f1_in.is_open() || !f2_out.is_open()) {
        cerr << "Ошибка открытия файлов!" << endl;
        return 1;
    }

    string firstLine;
    string firstWord = "";
    
    // Читаем первую строку, чтобы взять из нее первое слово
    if (getline(f1_in, firstLine)) {
        istringstream iss(firstLine);
        iss >> firstWord; // Извлекаем первое слово
    }

    // Возвращаемся в начало файла F1, так как первую строку мы уже прочитали
    f1_in.clear();
    f1_in.seekg(0, ios::beg);

    string currentLine;
    while (getline(f1_in, currentLine)) {
        bool hasMatch = false;
        istringstream iss(currentLine);
        string word;
        
        // Разбиваем строку на слова и ищем совпадение с первым словом
        while (iss >> word) {
            if (word == firstWord) {
                hasMatch = true;
                break;
            }
        }
        
        // Если совпадений нет, записываем строку в F2
        if (!hasMatch) {
            f2_out << currentLine << endl;
        }
    }
    
    f1_in.close();
    f2_out.close();
    cout << "Фильтрация выполнена, данные записаны в F2." << endl;

    // 3. Подсчет согласных букв в первой строке файла F2
    ifstream f2_in(filename2);
    if (!f2_in.is_open()) {
        cerr << "Ошибка открытия файла F2 для чтения!" << endl;
        return 1;
    }

    string f2_firstLine;
    int consonantCount = 0;

    if (getline(f2_in, f2_firstLine)) {
        for (char c : f2_firstLine) {
            if (isConsonant(c)) {
                consonantCount++;
            }
        }
        cout << "Первая строка файла F2: \"" << f2_firstLine << "\"" << endl;
        cout << "Количество согласных букв в первой строке файла F2: " << consonantCount << endl;
    } else {
        cout << "Файл F2 пуст или не содержит строк." << endl;
    }
    
    f2_in.close();

    return 0;
}