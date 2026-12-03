#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

// 1. Структура узла очереди
struct Node {
    int data;
    Node* next;
};

// Указатели на голову (начало) и хвост (конец) очереди
Node* head = nullptr;
Node* tail = nullptr;

// Инициализация очереди
void initQueue() {
    head = nullptr;
    tail = nullptr;
}

// Проверка на пустоту
bool isEmpty() {
    return head == nullptr;
}

// Добавление элемента в конец (Enqueue)
void push(int val) {
    Node* newNode = new Node;
    newNode->data = val;
    newNode->next = nullptr;
    
    if (isEmpty()) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
}

// Извлечение элемента из начала (Dequeue)
void pop() {
    if (isEmpty()) return;
    Node* temp = head;
    head = head->next;
    if (head == nullptr) {
        tail = nullptr; // Очередь опустела
    }
    delete temp;
}

// Получение первого элемента (Front)
int front() {
    if (isEmpty()) return -1;
    return head->data;
}

// Печать очереди (от головы к хвосту)
void printQueue(const string& title) {
    cout << title << ": ";
    if (isEmpty()) {
        cout << "[Пусто]" << endl;
        return;
    }
    Node* curr = head;
    while (curr) {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << endl;
}

// 2. Добавление элемента в начало (в голову очереди)
void pushFront(int val) {
    Node* newNode = new Node;
    newNode->data = val;
    newNode->next = head;
    head = newNode;
    
    if (tail == nullptr) {
        tail = newNode; // Если очередь была пуста
    }
}

// 2. Добавление элемента в конец (в хвост)
void pushBack(int val) {
    push(val); // Стандартное добавление в конец
}

// 2. Добавление по индексу (0 - голова)
void pushIndex(int val, int index) {
    if (index == 0) {
        pushFront(val);
        return;
    }
    
    Node* curr = head;
    for (int i = 0; i < index - 1 && curr != nullptr; i++) {
        curr = curr->next;
    }
    
    if (curr == nullptr) {
        cout << "Ошибка: индекс вне диапазона!" << endl;
        return;
    }
    
    Node* newNode = new Node{val, curr->next};
    curr->next = newNode;
    
    if (newNode->next == nullptr) {
        tail = newNode; // Если добавили в конец
    }
}

// 3. Добавление перед заданным элементом (по значению)
void pushBeforeValue(int target, int val) {
    if (isEmpty()) return;
    if (head->data == target) {
        pushFront(val);
        return;
    }
    
    Node* curr = head;
    while (curr->next != nullptr && curr->next->data != target) {
        curr = curr->next;
    }
    
    if (curr->next != nullptr) {
        Node* newNode = new Node{val, curr->next};
        curr->next = newNode;
    } else {
        cout << "Элемент " << target << " не найден." << endl;
    }
}

// 3. Добавление после заданного элемента (по значению)
void pushAfterValue(int target, int val) {
    Node* curr = head;
    while (curr != nullptr && curr->data != target) {
        curr = curr->next;
    }
    
    if (curr != nullptr) {
        Node* newNode = new Node{val, curr->next};
        curr->next = newNode;
        if (newNode->next == nullptr) {
            tail = newNode; // Если добавили в конец
        }
    } else {
        cout << "Элемент " << target << " не найден." << endl;
    }
}

// 4. Удаление K элементов начиная с заданного индекса
void removeKFromIndex(int index, int k) {
    if (isEmpty()) return;
    
    if (index == 0) {
        for (int i = 0; i < k && !isEmpty(); i++) {
            pop();
        }
        return;
    }
    
    Node* curr = head;
    for (int i = 0; i < index - 1 && curr != nullptr; i++) {
        curr = curr->next;
    }
    
    if (curr == nullptr || curr->next == nullptr) {
        cout << "Ошибка: индекс вне диапазона!" << endl;
        return;
    }
    
    for (int i = 0; i < k && curr->next != nullptr; i++) {
        Node* temp = curr->next;
        curr->next = temp->next;
        if (temp == tail) {
            tail = curr; // Обновили хвост
        }
        delete temp;
    }
}

// 6. Сортировка очереди методом вставки (по возрастанию)
// Для этого используем дополнительную очередь, чтобы не нарушить структуру
void sortQueueInsertion() {
    if (isEmpty()) return;
    
    Node* sortedHead = nullptr;
    Node* sortedTail = nullptr;
    
    while (!isEmpty()) {
        int val = front();
        pop();
        
        // Если отсортированная очередь пуста или новый элемент меньше головы
        if (sortedHead == nullptr || val <= sortedHead->data) {
            Node* newNode = new Node{val, sortedHead};
            sortedHead = newNode;
            if (sortedTail == nullptr) sortedTail = newNode;
        } else {
            // Ищем место для вставки
            Node* curr = sortedHead;
            while (curr->next != nullptr && curr->next->data < val) {
                curr = curr->next;
            }
            
            Node* newNode = new Node{val, curr->next};
            curr->next = newNode;
            
            if (newNode->next == nullptr) {
                sortedTail = newNode; // Обновили хвост
            }
        }
    }
    
    // Возвращаем элементы обратно в исходную очередь
    while (sortedHead != nullptr) {
        push(sortedHead->data);
        Node* temp = sortedHead;
        sortedHead = sortedHead->next;
        delete temp;
    }
}

// 7. Уничтожение очереди
void destroyQueue() {
    while (!isEmpty()) {
        pop();
    }
}

// ==========================================
// ГЛАВНАЯ ФУНКЦИЯ
// ==========================================
int main() {
    SetConsoleOutputCP(65001); 
    setlocale(LC_ALL, ".UTF8");
    
    initQueue();
    
    // 1. Создание
    push(10);
    push(20);
    push(30);
    printQueue("Исходная очередь (голова слева)");

    // 2. Добавление
    pushFront(5);
    printQueue("Добавили 5 в начало");
    
    pushBack(40);
    printQueue("Добавили 40 в конец");
    
    pushIndex(15, 2);
    printQueue("Добавили 15 по индексу 2");

    // 3. Добавление перед/после
    pushBeforeValue(20, 18);
    printQueue("Добавили 18 перед 20");
    
    pushAfterValue(20, 22);
    printQueue("Добавили 22 после 20");

    // 4. Удаление K элементов с индекса
    removeKFromIndex(1, 2);
    printQueue("Удалили 2 элемента с индекса 1");

    // 6. Сортировка
    sortQueueInsertion();
    printQueue("Отсортировали по возрастанию");

    // 7. Удаление
    destroyQueue();
    printQueue("После уничтожения");

    return 0;
}