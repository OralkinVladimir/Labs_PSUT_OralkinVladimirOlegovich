#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

// ==========================================
// 1. СТРУКТУРЫ ДАННЫХ
// ==========================================

// Однонаправленный список
struct Node1 {
    int data;
    Node1* next;
};

// Двунаправленный список
struct Node2 {
    int data;
    Node2* prev;
    Node2* next;
};

// ==========================================
// ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ (Печать)
// ==========================================
void printList1(Node1* head) {
    if (!head) { cout << "[Пусто]"; return; }
    Node1* curr = head;
    while (curr) {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << endl;
}

void printList2(Node2* head) {
    if (!head) { cout << "[Пусто]"; return; }
    Node2* curr = head;
    while (curr) {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << endl;
}

// ==========================================
// 2. ОПЕРАЦИИ ДЛЯ ОДНОНАПРАВЛЕННОГО СПИСКА (Node1)
// ==========================================

// Добавление в начало
Node1* addFirst1(Node1* head, int val) {
    Node1* newNode = new Node1{val, head};
    return newNode;
}

// Добавление в конец
Node1* addLast1(Node1* head, int val) {
    Node1* newNode = new Node1{val, nullptr};
    if (!head) return newNode;
    Node1* curr = head;
    while (curr->next) curr = curr->next;
    curr->next = newNode;
    return head;
}

// Добавление по индексу (0-based)
Node1* addIndex1(Node1* head, int val, int index) {
    if (index == 0) return addFirst1(head, val);
    Node1* curr = head;
    for (int i = 0; i < index - 1 && curr; i++) curr = curr->next;
    if (!curr) return head; // Индекс вне диапазона
    Node1* newNode = new Node1{val, curr->next};
    curr->next = newNode;
    return head;
}

// Добавление перед заданным элементом (по значению)
Node1* addBefore1(Node1* head, int target, int val) {
    if (!head) return nullptr;
    if (head->data == target) return addFirst1(head, val);
    Node1* curr = head;
    while (curr->next && curr->next->data != target) curr = curr->next;
    if (curr->next) {
        Node1* newNode = new Node1{val, curr->next};
        curr->next = newNode;
    }
    return head;
}

// Добавление после заданного элемента
Node1* addAfter1(Node1* head, int target, int val) {
    Node1* curr = head;
    while (curr && curr->data != target) curr = curr->next;
    if (curr) {
        Node1* newNode = new Node1{val, curr->next};
        curr->next = newNode;
    }
    return head;
}

// Удаление k элементов с заданного индекса
Node1* removeKFromIndex1(Node1* head, int index, int k) {
    if (!head) return nullptr;
    if (index == 0) {
        for (int i = 0; i < k && head; i++) {
            Node1* temp = head;
            head = head->next;
            delete temp;
        }
        return head;
    }
    Node1* curr = head;
    for (int i = 0; i < index - 1 && curr; i++) curr = curr->next;
    if (!curr) return head;
    
    for (int i = 0; i < k && curr->next; i++) {
        Node1* temp = curr->next;
        curr->next = temp->next;
        delete temp;
    }
    return head;
}

// Сортировка вставками (по возрастанию)
Node1* sortList1(Node1* head) {
    if (!head || !head->next) return head;
    Node1* sorted = nullptr;
    Node1* curr = head;
    while (curr) {
        Node1* next = curr->next;
        if (!sorted || sorted->data >= curr->data) {
            curr->next = sorted;
            sorted = curr;
        } else {
            Node1* temp = sorted;
            while (temp->next && temp->next->data < curr->data) {
                temp = temp->next;
            }
            curr->next = temp->next;
            temp->next = curr;
        }
        curr = next;
    }
    return sorted;
}

// Удаление списка
void destroyList1(Node1*& head) {
    while (head) {
        Node1* temp = head;
        head = head->next;
        delete temp;
    }
}

// ==========================================
// 3. ОПЕРАЦИИ ДЛЯ ДВУНАПРАВЛЕННОГО СПИСКА (Node2)
// ==========================================

// Добавление в начало
Node2* addFirst2(Node2* head, int val) {
    Node2* newNode = new Node2{val, nullptr, head};
    if (head) head->prev = newNode;
    return newNode;
}

// Добавление в конец
Node2* addLast2(Node2* head, int val) {
    Node2* newNode = new Node2{val, nullptr, nullptr};
    if (!head) return newNode;
    Node2* curr = head;
    while (curr->next) curr = curr->next;
    curr->next = newNode;
    newNode->prev = curr;
    return head;
}

// Добавление по индексу
Node2* addIndex2(Node2* head, int val, int index) {
    if (index == 0) return addFirst2(head, val);
    Node2* curr = head;
    for (int i = 0; i < index - 1 && curr; i++) curr = curr->next;
    if (!curr) return head;
    Node2* newNode = new Node2{val, curr, curr->next};
    if (curr->next) curr->next->prev = newNode;
    curr->next = newNode;
    return head;
}

// Добавление перед заданным
Node2* addBefore2(Node2* head, int target, int val) {
    Node2* curr = head;
    while (curr && curr->data != target) curr = curr->next;
    if (!curr) return head;
    if (curr == head) return addFirst2(head, val);
    
    Node2* newNode = new Node2{val, curr->prev, curr};
    curr->prev->next = newNode;
    curr->prev = newNode;
    return head;
}

// Добавление после заданного
Node2* addAfter2(Node2* head, int target, int val) {
    Node2* curr = head;
    while (curr && curr->data != target) curr = curr->next;
    if (!curr) return head;
    
    Node2* newNode = new Node2{val, curr, curr->next};
    if (curr->next) curr->next->prev = newNode;
    curr->next = newNode;
    return head;
}

// Удаление k элементов с индекса
Node2* removeKFromIndex2(Node2* head, int index, int k) {
    if (!head) return nullptr;
    Node2* curr = head;
    for (int i = 0; i < index && curr; i++) curr = curr->next;
    
    for (int i = 0; i < k && curr; i++) {
        Node2* nextNode = curr->next;
        if (curr->prev) curr->prev->next = curr->next;
        else head = curr->next;
        
        if (curr->next) curr->next->prev = curr->prev;
        
        delete curr;
        curr = nextNode;
    }
    return head;
}

// Сортировка вставками (по возрастанию)
Node2* sortList2(Node2* head) {
    if (!head || !head->next) return head;
    Node2* sorted = nullptr;
    Node2* curr = head;
    while (curr) {
        Node2* next = curr->next;
        if (!sorted || sorted->data >= curr->data) {
            curr->prev = nullptr;
            curr->next = sorted;
            if (sorted) sorted->prev = curr;
            sorted = curr;
        } else {
            Node2* temp = sorted;
            while (temp->next && temp->next->data < curr->data) {
                temp = temp->next;
            }
            curr->prev = temp;
            curr->next = temp->next;
            if (temp->next) temp->next->prev = curr;
            temp->next = curr;
        }
        curr = next;
    }
    return sorted;
}

// Удаление списка
void destroyList2(Node2*& head) {
    while (head) {
        Node2* temp = head;
        head = head->next;
        delete temp;
    }
}

// ==========================================
// 4. ГЛАВНАЯ ФУНКЦИЯ (Демонстрация)
// ==========================================
int main() {
    SetConsoleOutputCP(65001); // UTF-8 для Windows
    setlocale(LC_ALL, ".UTF8");

    cout << "=== ДЕМОНСТРАЦИЯ РАБОТЫ С ОДНОНАПРАВЛЕННЫМ СПИСКОМ ===" << endl;
    Node1* head1 = nullptr;
    head1 = addLast1(head1, 10);
    head1 = addLast1(head1, 20);
    head1 = addFirst1(head1, 5);
    cout << "Исходный (5 10 20): "; printList1(head1);
    
    head1 = addIndex1(head1, 15, 2);
    cout << "Добавили 15 по индексу 2: "; printList1(head1);
    
    head1 = addBefore1(head1, 20, 18);
    cout << "Добавили 18 перед 20: "; printList1(head1);
    
    head1 = addAfter1(head1, 5, 7);
    cout << "Добавили 7 после 5: "; printList1(head1);
    
    head1 = removeKFromIndex1(head1, 1, 2);
    cout << "Удалили 2 элемента с индекса 1: "; printList1(head1);
    
    head1 = sortList1(head1);
    cout << "Отсортировали: "; printList1(head1);
    
    destroyList1(head1);


    cout << "\n=== ДЕМОНСТРАЦИЯ РАБОТЫ С ДВУНАПРАВЛЕННЫМ СПИСКОМ ===" << endl;
    Node2* head2 = nullptr;
    head2 = addLast2(head2, 10);
    head2 = addLast2(head2, 20);
    head2 = addFirst2(head2, 5);
    cout << "Исходный (5 10 20): "; printList2(head2);
    
    head2 = addIndex2(head2, 15, 2);
    cout << "Добавили 15 по индексу 2: "; printList2(head2);
    
    head2 = addBefore2(head2, 20, 18);
    cout << "Добавили 18 перед 20: "; printList2(head2);
    
    head2 = addAfter2(head2, 5, 7);
    cout << "Добавили 7 после 5: "; printList2(head2);
    
    head2 = removeKFromIndex2(head2, 1, 2);
    cout << "Удалили 2 элемента с индекса 1: "; printList2(head2);
    
    head2 = sortList2(head2);
    cout << "Отсортировали: "; printList2(head2);
    
    destroyList2(head2);

    return 0;
}