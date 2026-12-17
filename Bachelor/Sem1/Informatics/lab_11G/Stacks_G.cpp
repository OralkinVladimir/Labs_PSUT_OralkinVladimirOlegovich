#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

// 1. Структура узла стека
struct Node {
    int data;
    Node* next;
};

// Глобальные указатели на вершину (в C++ лучше передавать в функции, но для простоты сделаем так)
Node* top = nullptr;

// Инициализация стека
void initStack() {
    top = nullptr;
}

// Проверка на пустоту
bool isEmpty() {
    return top == nullptr;
}

// Добавление элемента (Push)
void push(int val) {
    Node* newNode = new Node;
    newNode->data = val;
    newNode->next = top;
    top = newNode;
}

// Извлечение элемента (Pop)
void pop() {
    if (isEmpty()) return;
    Node* temp = top;
    top = top->next;
    delete temp;
}

// Получение значения с вершины (Peek)
int peek() {
    if (isEmpty()) return -1; // Или можно выбрасывать исключение
    return top->data;
}

// Печать стека (создаем копию, чтобы не разрушить оригинал)
void printStack(const string& title) {
    cout << title << ": ";
    if (isEmpty()) {
        cout << "[Пусто]" << endl;
        return;
    }
    
    // Создаем временный стек для печати
    Node* temp = nullptr;
    Node* curr = top;
    while (curr) {
        Node* newNode = new Node{curr->data, temp};
        temp = newNode;
        curr = curr->next;
    }
    
    // Печатаем из временного
    curr = temp;
    while (curr) {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << endl;
    
    // Удаляем временный стек
    while (temp) {
        Node* toDel = temp;
        temp = temp->next;
        delete toDel;
    }
}

// 2. Добавление элемента в начало (вершину)
void pushFront(int val) {
    push(val);
}

// 2. Добавление элемента в конец (дно)
void pushBack(int val) {
    // Чтобы добавить в конец, нужно перевернуть стек
    Node* temp = nullptr;
    while (!isEmpty()) {
        int v = peek();
        pop();
        Node* newNode = new Node{v, temp};
        temp = newNode;
    }
    // Теперь добавляем элемент в пустой стек (он станет дном)
    push(val);
    // Возвращаем элементы обратно
    while (temp) {
        push(temp->data);
        Node* toDel = temp;
        temp = temp->next;
        delete toDel;
    }
}

// 2. Добавление по индексу (0 - вершина, size-1 - дно)
void pushIndex(int val, int index) {
    if (index == 0) {
        pushFront(val);
        return;
    }
    
    Node* temp = nullptr;
    int count = 0;
    
    // Снимаем элементы до нужного индекса
    while (!isEmpty() && count < index) {
        Node* newNode = new Node{peek(), temp};
        temp = newNode;
        pop();
        count++;
    }
    
    if (count < index) {
        cout << "Ошибка: индекс вне диапазона!" << endl;
        // Возвращаем как было
        while (temp) {
            push(temp->data);
            Node* toDel = temp;
            temp = temp->next;
            delete toDel;
        }
        return;
    }
    
    push(val); // Вставляем элемент
    
    // Возвращаем снятые элементы
    while (temp) {
        push(temp->data);
        Node* toDel = temp;
        temp = temp->next;
        delete toDel;
    }
}

// 3. Добавление перед заданным элементом
void pushBeforeValue(int target, int val) {
    Node* temp = nullptr;
    bool found = false;
    
    while (!isEmpty()) {
        if (peek() == target) {
            push(val); // Вставляем перед
            found = true;
            break;
        }
        Node* newNode = new Node{peek(), temp};
        temp = newNode;
        pop();
    }
    
    // Возвращаем обратно
    while (temp) {
        push(temp->data);
        Node* toDel = temp;
        temp = temp->next;
        delete toDel;
    }
    
    if (!found) cout << "Элемент " << target << " не найден." << endl;
}

// 3. Добавление после заданного элемента
void pushAfterValue(int target, int val) {
    Node* temp = nullptr;
    bool found = false;
    
    while (!isEmpty()) {
        if (peek() == target) {
            temp = new Node{val, temp}; // Запоминаем, что после target будет val
            found = true;
            break;
        }
        Node* newNode = new Node{peek(), temp};
        temp = newNode;
        pop();
    }
    
    // Возвращаем обратно
    while (temp) {
        push(temp->data);
        Node* toDel = temp;
        temp = temp->next;
        delete toDel;
    }
    
    if (!found) cout << "Элемент " << target << " не найден." << endl;
}

// 4. Удаление K элементов с заданного индекса
void removeKFromIndex(int index, int k) {
    Node* temp = nullptr;
    int count = 0;
    
    // Снимаем до индекса
    while (!isEmpty() && count < index) {
        Node* newNode = new Node{peek(), temp};
        temp = newNode;
        pop();
        count++;
    }
    
    if (count < index) {
        cout << "Ошибка: индекс вне диапазона!" << endl;
        // Возвращаем
        while (temp) {
            push(temp->data);
            Node* toDel = temp;
            temp = temp->next;
            delete toDel;
        }
        return;
    }
    
    // Удаляем K элементов
    for (int i = 0; i < k && !isEmpty(); i++) {
        pop();
    }
    
    // Возвращаем снятые
    while (temp) {
        push(temp->data);
        Node* toDel = temp;
        temp = temp->next;
        delete toDel;
    }
}

// 6. Сортировка стека методом вставки
void sortStackInsertion() {
    Node* sortedTop = nullptr; // Отсортированный стек
    
    while (!isEmpty()) {
        int tempVal = peek();
        pop();
        
        // Пока верхушка отсортированного больше tempVal, кидаем обратно
        while (sortedTop != nullptr && sortedTop->data > tempVal) {
            push(sortedTop->data);
            Node* toDel = sortedTop;
            sortedTop = sortedTop->next;
            delete toDel;
        }
        
        // Вставляем в отсортированный
        Node* newNode = new Node{tempVal, sortedTop};
        sortedTop = newNode;
    }
    
    // Переносим обратно в основной стек
    while (sortedTop) {
        push(sortedTop->data);
        Node* toDel = sortedTop;
        sortedTop = sortedTop->next;
        delete toDel;
    }
}

// 7. Уничтожение стека
void destroyStack() {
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

    cout << "=== РУЧНАЯ РЕАЛИЗАЦИЯ СТЕКА  ===" << endl;
    initStack();
    
    // 1. Создание
    push(10);
    push(20);
    push(30);
    printStack("Исходный стек (вершина слева)");

    // 2. Добавление
    pushFront(5);
    printStack("Добавили 5 в начало");
    
    pushBack(40);
    printStack("Добавили 40 в конец");
    
    pushIndex(15, 2);
    printStack("Добавили 15 по индексу 2");

    // 3. Добавление перед/после
    pushBeforeValue(20, 18);
    printStack("Добавили 18 перед 20");
    
    pushAfterValue(20, 22);
    printStack("Добавили 22 после 20");

    // 4. Удаление K элементов с индекса
    removeKFromIndex(1, 2);
    printStack("Удалили 2 элемента с индекса 1");

    // 6. Сортировка
    sortStackInsertion();
    printStack("Отсортировали по возрастанию");

    // 7. Удаление
    destroyStack();
    printStack("После уничтожения");

    return 0;
}