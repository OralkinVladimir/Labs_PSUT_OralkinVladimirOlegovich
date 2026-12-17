#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <windows.h>

using namespace std;

// Включаем поддержку UTF-8 в консоли Windows
void setupConsole() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, "ru_RU.UTF-8");
}

struct Node {
    char* data;
    Node* prev;
    Node* next;
};

void initList(Node*& head, Node*& tail) {
    head = nullptr;
    tail = nullptr;
}

void addToFront(Node*& head, Node*& tail, const char* str) {
    Node* newNode = new Node;
    size_t len = strlen(str);
    newNode->data = new char[len + 1];
    strcpy(newNode->data, str);
    
    newNode->prev = nullptr;
    newNode->next = head;

    if (head != nullptr) {
        head->prev = newNode;
    } else {
        tail = newNode;
    }
    head = newNode;
}

void removeByIndex(Node*& head, Node*& tail, int index) {
    if (head == nullptr) return;
    
    Node* current = head;
    int count = 1;
    while (current != nullptr && count < index) {
        current = current->next;
        count++;
    }

    if (current == nullptr) return;

    if (current->prev != nullptr) {
        current->prev->next = current->next;
    } else {
        head = current->next;
    }

    if (current->next != nullptr) {
        current->next->prev = current->prev;
    } else {
        tail = current->prev;
    }

    delete[] current->data;
    delete current;
}

void printList(Node* head) {
    if (head == nullptr) {
        cout << "Список пустой" << endl;
        return;
    }
    Node* current = head;
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->next;
    }
    cout << endl;
}

void saveToFile(Node* head, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка открытия файла для записи!" << endl;
        return;
    }
    Node* current = head;
    while (current != nullptr) {
        file << current->data << endl;
        current = current->next;
    }
    file.close();
}

void destroyList(Node*& head, Node*& tail) {
    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->next;
        delete[] current->data;
        delete current;
        current = nextNode;
    }
    head = nullptr;
    tail = nullptr;
}

void loadFromFile(Node*& head, Node*& tail, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка открытия файла для чтения!" << endl;
        return;
    }
    
    destroyList(head, tail);
    
    string line;
    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back(); // Убираем символ возврата каретки, если он есть
        }
        
        Node* newNode = new Node;
        size_t len = line.length();
        newNode->data = new char[len + 1];
        strcpy(newNode->data, line.c_str());
        
        newNode->next = nullptr;
        newNode->prev = tail;

        if (tail != nullptr) {
            tail->next = newNode;
        } else {
            head = newNode;
        }
        tail = newNode;
    }
    file.close();
}

int main() {
    setupConsole();

    Node* head;
    Node* tail;
    initList(head, tail);

    int n;
    cout << "Введите количество элементов для создания списка: ";
    cin >> n;

    cout << "Введите элементы списка (строки): " << endl;
    for (int i = 0; i < n; ++i) {
        string str;
        cin >> str;
        addToFront(head, tail, str.c_str());
    }

    cout << "Исходный список: ";
    printList(head);

    int k;
    cout << "Сколько элементов удалить? ";
    cin >> k;
    for (int i = 0; i < k; ++i) {
        int index;
        cout << "Введите номер элемента для удаления (от 1 до " << (n - i) << "): ";
        cin >> index;
        removeByIndex(head, tail, index);
    }

    cout << "Список после удаления: ";
    printList(head);

    cout << "Сколько элементов добавить в начало? ";
    cin >> k;
    cout << "Введите " << k << " новых элементов: " << endl;
    for (int i = 0; i < k; ++i) {
        string str;
        cin >> str;
        addToFront(head, tail, str.c_str());
    }

    cout << "Список после добавления: ";
    printList(head);

    saveToFile(head, "list.txt");
    cout << "Список сохранен в файл list.txt" << endl;

    destroyList(head, tail);
    cout << "Список уничтожен. Проверка печати: ";
    printList(head);

    loadFromFile(head, tail, "list.txt");
    cout << "Список восстановлен из файла: ";
    printList(head);

    destroyList(head, tail);

    return 0;
}