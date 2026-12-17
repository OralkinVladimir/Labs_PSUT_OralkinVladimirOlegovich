#include <iostream>
#include <clocale>
#include <fstream>
#include <cstring>
#include <string>
#include <windows.h> // Для SetConsoleOutputCP

using namespace std;

// Структура узла стека (двусвязный список)
struct Node {
    char* data;     // Ключевое поле типа *char (строка)
    Node* prev;     // Указатель на предыдущий элемент
    Node* next;     // Указатель на следующий элемент
};

Node* topNode = nullptr;
Node* bottomNode = nullptr;

// 1. Создание пустого стека
void initStack() {
    topNode = nullptr;
    bottomNode = nullptr;
}

// 2. Добавление элемента в стек (Push)
void push(const char* str) {
    Node* newNode = new Node;
    
    size_t len = strlen(str);
    newNode->data = new char[len + 1];
    strcpy(newNode->data, str); 
    
    newNode->prev = nullptr;
    newNode->next = topNode; 

    if (topNode != nullptr) {
        topNode->prev = newNode;
    } else {
        bottomNode = newNode; 
    }
    topNode = newNode; 
}

// 3. Удаление элемента из стека (Pop)
void pop() {
    if (topNode == nullptr) {
        cout << "Стек пуст, удалять нечего." << endl;
        return;
    }
    
    Node* temp = topNode;
    topNode = topNode->next; 

    if (topNode != nullptr) {
        topNode->prev = nullptr;
    } else {
        bottomNode = nullptr; 
    }

    delete[] temp->data;
    delete temp;
}

// 4. Печать стека
void printStack() {
    if (topNode == nullptr) {
        cout << "Стек пустой" << endl;
        return;
    }
    Node* current = topNode;
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->next;
    }
    cout << endl;
}

// 5. Запись стека в файл
void saveToFile(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка открытия файла для записи!" << endl;
        return;
    }
    Node* current = topNode;
    while (current != nullptr) {
        file << current->data << endl;
        current = current->next;
    }
    file.close();
}

// 6. Уничтожение стека
void destroyStack() {
    Node* current = topNode;
    while (current != nullptr) {
        Node* nextNode = current->next;
        delete[] current->data;
        delete current;
        current = nextNode;
    }
    topNode = nullptr;
    bottomNode = nullptr;
}

// 7. Восстановление стека из файла
void loadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка открытия файла для чтения!" << endl;
        return;
    }
    
    destroyStack(); 
    
    string line;
    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back(); 
        }
        push(line.c_str());
    }
    file.close();
}

int main() {
    // Включаем поддержку UTF-8 в консоли Windows
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    
    // Устанавливаем локаль для корректной работы строк
    setlocale(LC_ALL, ".UTF8");

    initStack();

    int n;
    cout << "Введите количество элементов для создания стека: ";
    cin >> n;

    cout << "Введите элементы стека (строки): " << endl;
    for (int i = 0; i < n; ++i) {
        string str;
        cin >> str;
        push(str.c_str());
    }

    cout << "Исходный стек (вершина слева): ";
    printStack();

    int k;
    cout << "Сколько элементов удалить с вершины? ";
    cin >> k;
    for (int i = 0; i < k; ++i) {
        pop();
    }

    cout << "Стек после удаления: ";
    printStack();

    cout << "Сколько элементов добавить в начало (на вершину)? ";
    cin >> k;
    cout << "Введите " << k << " новых элементов: " << endl;
    for (int i = 0; i < k; ++i) {
        string str;
        cin >> str;
        push(str.c_str());
    }

    cout << "Стек после добавления: ";
    printStack();

    saveToFile("stack.txt");
    cout << "Стек сохранен в файл stack.txt" << endl;

    destroyStack();
    cout << "Стек уничтожен. Проверка печати: ";
    printStack();

    loadFromFile("stack.txt");
    cout << "Стек восстановлен из файла: ";
    printStack();

    destroyStack();

    return 0;
}