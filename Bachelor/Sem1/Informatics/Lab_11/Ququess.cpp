#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <windows.h>

using namespace std;

// ==========================================
// ВКЛЮЧЕНИЕ ПОДДЕРЖКИ UTF-8 В КОНСОЛИ WINDOWS
// ==========================================
void setupConsole()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, "ru_RU.UTF-8");
}

// ==========================================
// 1. СТРУКТУРА УЗЛА ОЧЕРЕДИ
// ==========================================
struct Node
{
    char* data;
    Node* prev;
    Node* next;
};

// ==========================================
// 2. ИНИЦИАЛИЗАЦИЯ ОЧЕРЕДИ
// ==========================================
void initQueue(Node*& head, Node*& tail)
{
    head = nullptr;
    tail = nullptr;
}

// ==========================================
// 3. ДОБАВЛЕНИЕ В ГОЛОВУ ОЧЕРЕДИ (push_front)
// ==========================================
void addToFront(Node*& head, Node*& tail, const char* str)
{
    Node* newNode = new Node;
    size_t len = strlen(str);
    newNode->data = new char[len + 1];
    strcpy(newNode->data, str);

    newNode->prev = nullptr;
    newNode->next = head;

    if (head != nullptr)
    {
        head->prev = newNode;
    }
    else
    {
        tail = newNode;
    }

    head = newNode;
}

// ==========================================
// 4. УДАЛЕНИЕ ЭЛЕМЕНТА ПО НОМЕРУ (1-based)
// ==========================================
void removeByIndex(Node*& head, Node*& tail, int index)
{
    if (head == nullptr)
    {
        return;
    }

    Node* current = head;
    int count = 1;

    while (current != nullptr && count < index)
    {
        current = current->next;
        count++;
    }

    if (current == nullptr)
    {
        return;
    }

    if (current->prev != nullptr)
    {
        current->prev->next = current->next;
    }
    else
    {
        head = current->next;
    }

    if (current->next != nullptr)
    {
        current->next->prev = current->prev;
    }
    else
    {
        tail = current->prev;
    }

    delete[] current->data;
    delete current;
}

// ==========================================
// 5. ПЕЧАТЬ ОЧЕРЕДИ
// ==========================================
void printQueue(Node* head)
{
    if (head == nullptr)
    {
        cout << "Очередь пустая" << endl;
        return;
    }

    Node* current = head;
    while (current != nullptr)
    {
        cout << current->data << " ";
        current = current->next;
    }
    cout << endl;
}

// ==========================================
// 6. СОХРАНЕНИЕ ОЧЕРЕДИ В ФАЙЛ
// ==========================================
void saveToFile(Node* head, const string& filename)
{
    ofstream file(filename);
    if (!file.is_open())
    {
        cout << "Ошибка открытия файла для записи!" << endl;
        return;
    }

    Node* current = head;
    while (current != nullptr)
    {
        file << current->data << endl;
        current = current->next;
    }

    file.close();
}

// ==========================================
// 7. УНИЧТОЖЕНИЕ ОЧЕРЕДИ
// ==========================================
void destroyQueue(Node*& head, Node*& tail)
{
    Node* current = head;
    while (current != nullptr)
    {
        Node* nextNode = current->next;
        delete[] current->data;
        delete current;
        current = nextNode;
    }

    head = nullptr;
    tail = nullptr;
}

// ==========================================
// 8. ЗАГРУЗКА ОЧЕРЕДИ ИЗ ФАЙЛА
// ==========================================
void loadFromFile(Node*& head, Node*& tail, const string& filename)
{
    ifstream file(filename);
    if (!file.is_open())
    {
        cout << "Ошибка открытия файла для чтения!" << endl;
        return;
    }

    destroyQueue(head, tail);

    string line;
    while (getline(file, line))
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        Node* newNode = new Node;
        size_t len = line.length();
        newNode->data = new char[len + 1];
        strcpy(newNode->data, line.c_str());

        newNode->next = nullptr;
        newNode->prev = tail;

        if (tail != nullptr)
        {
            tail->next = newNode;
        }
        else
        {
            head = newNode;
        }

        tail = newNode;
    }

    file.close();
}

// ==========================================
// 9. ГЛАВНАЯ ФУНКЦИЯ
// ==========================================
int main()
{
    setupConsole();

    Node* head;
    Node* tail;
    initQueue(head, tail);

    int n;
    cout << "Введите количество элементов для создания очереди: ";
    cin >> n;

    cout << "Введите элементы очереди (строки): " << endl;
    for (int i = 0; i < n; ++i)
    {
        string str;
        cin >> str;
        addToFront(head, tail, str.c_str());
    }

    cout << "Исходная очередь: ";
    printQueue(head);

    int k;
    cout << "Сколько элементов удалить: ";
    cin >> k;
    for (int i = 0; i < k; ++i)
    {
        int index;
        cout << "Введите номер элемента для удаления (от 1 до " << (n - i) << "): ";
        cin >> index;
        removeByIndex(head, tail, index);
    }

    cout << "Очередь после удаления: ";
    printQueue(head);

    cout << "Сколько элементов добавить в начало: ";
    cin >> k;
    cout << "Введите " << k << " новых элементов: " << endl;
    for (int i = 0; i < k; ++i)
    {
        string str;
        cin >> str;
        addToFront(head, tail, str.c_str());
    }

    cout << "Очередь после добавления: ";
    printQueue(head);

    saveToFile(head, "queue.txt");
    cout << "Очередь сохранена в файл queue.txt" << endl;

    destroyQueue(head, tail);
    cout << "Очередь уничтожена. Проверка печати: ";
    printQueue(head);

    loadFromFile(head, tail, "queue.txt");
    cout << "Очередь восстановлена из файла: ";
    printQueue(head);

    destroyQueue(head, tail);

    return 0;
}