#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

// ==========================================
// 1. СТРУКТУРЫ ДАННЫХ
// ==========================================

struct Node1 { int data; Node1* next; };
struct Node2 { int data; Node2* prev; Node2* next; };

// ==========================================
// ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ (Печать)
// ==========================================

void printQueue1(Node1* head) {
    if (!head) { cout << "[Очередь пуста]" << endl; return; }
    for (Node1* c = head; c; c = c->next) cout << c->data << " ";
    cout << endl;
}

void printQueue2(Node2* head) {
    if (!head) { cout << "[Очередь пуста]" << endl; return; }
    for (Node2* c = head; c; c = c->next) cout << c->data << " ";
    cout << endl;
}

// ==========================================
// 2. ОПЕРАЦИИ ДЛЯ ОЧЕРЕДИ НА ОДНОНАПРАВЛЕННОМ СПИСКЕ
// ==========================================

Node1* pushBack1(Node1* head, int val) {
    Node1* n = new Node1{val, nullptr};
    if (!head) return n;
    Node1* c = head;
    while (c->next) c = c->next;
    c->next = n;
    return head;
}

Node1* pushFront1(Node1* head, int val) { return new Node1{val, head}; }

Node1* popFront1(Node1* head, int& outVal) {
    if (!head) { cout << "Очередь пуста!" << endl; return nullptr; }
    outVal = head->data;
    Node1* t = head;
    head = head->next;
    delete t;
    return head;
}

Node1* addIndex1(Node1* head, int val, int index) {
    if (index < 0) { cout << "Некорректный индекс!" << endl; return head; }
    if (index == 0) return pushFront1(head, val);
    Node1* c = head;
    for (int i = 0; i < index - 1 && c; i++) c = c->next;
    if (!c) { cout << "Индекс вне диапазона!" << endl; return head; }
    c->next = new Node1{val, c->next};
    return head;
}

Node1* addBefore1(Node1* head, int target, int val) {
    if (!head) { cout << "Очередь пуста!" << endl; return nullptr; }
    if (head->data == target) return pushFront1(head, val);
    Node1* c = head;
    while (c->next && c->next->data != target) c = c->next;
    if (c->next) c->next = new Node1{val, c->next};
    else cout << "Элемент " << target << " не найден!" << endl;
    return head;
}

Node1* addAfter1(Node1* head, int target, int val) {
    Node1* c = head;
    while (c && c->data != target) c = c->next;
    if (c) c->next = new Node1{val, c->next};
    else cout << "Элемент " << target << " не найден!" << endl;
    return head;
}

Node1* removeKFromIndex1(Node1* head, int index, int k) {
    if (!head) { cout << "Очередь пуста!" << endl; return nullptr; }
    if (index < 0 || k < 0) { cout << "Некорректные параметры!" << endl; return head; }
    if (index == 0) {
        for (int i = 0; i < k && head; i++) { Node1* t = head; head = head->next; delete t; }
        return head;
    }
    Node1* c = head;
    for (int i = 0; i < index - 1 && c; i++) c = c->next;
    if (!c) { cout << "Индекс вне диапазона!" << endl; return head; }
    for (int i = 0; i < k && c->next; i++) { Node1* t = c->next; c->next = t->next; delete t; }
    return head;
}

Node1* insertKFromIndex1(Node1* head, int index, int k) {
    if (index < 0 || k < 0) { cout << "Некорректные параметры!" << endl; return head; }
    for (int i = 0; i < k; i++) {
        int v; cout << "  Введите значение #" << (i + 1) << ": "; cin >> v;
        while (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); cout << "Ошибка! Повторите: "; cin >> v; }
        head = addIndex1(head, v, index + i);
    }
    return head;
}

// ============================================================
// СОРТИРОВКА ВСТАВКАМИ (однонаправленный) — с трассировкой
// ============================================================
Node1* sortQueue1(Node1* head, bool ascending = true) {
    cout << "\n=== СОРТИРОВКА ВСТАВКАМИ (однонаправленный) ===" << endl;
    cout << "Порядок: " << (ascending ? "по возрастанию" : "по убыванию") << endl;
    cout << "Исходная очередь: "; printQueue1(head);

    if (!head || !head->next) {
        cout << "Слишком короткая — сортировка не требуется. Итераций: 0" << endl;
        return head;
    }

    Node1* sorted = nullptr;
    Node1* curr = head;
    int outer = 0, inner = 0, cmp = 0;

    while (curr) {
        outer++;
        Node1* next = curr->next;

        cout << "\n--- Внешняя итерация #" << outer << " ---" << endl;
        cout << "  Берём узел: " << curr->data << endl;
        cout << "  Отсортировано до: "; printQueue1(sorted);

        bool before = (!sorted) || (ascending ? (sorted->data >= curr->data)
                                             : (sorted->data <= curr->data));
        if (before) {
            cmp++;
            cout << "  Сравнение: " << curr->data << " " << (ascending ? ">=" : "<=") << " "
                 << (sorted ? to_string(sorted->data) : "пусто")
                 << " -> вставляем в НАЧАЛО" << endl;
            curr->next = sorted;
            sorted = curr;
        } else {
            Node1* temp = sorted;
            cout << "  Ищем место для " << curr->data << ":" << endl;
            while (temp->next && (ascending ? (temp->next->data < curr->data)
                                            : (temp->next->data > curr->data))) {
                inner++; cmp++;
                cout << "    Внутр. итерация #" << inner << ": " << temp->next->data
                     << " " << (ascending ? "<" : ">") << " " << curr->data
                     << " -> идём дальше" << endl;
                temp = temp->next;
            }
            if (temp->next) {
                cmp++;
                cout << "    Сравнение: " << temp->next->data << " "
                     << (ascending ? ">=" : "<=") << " " << curr->data
                     << " -> место после " << temp->data << endl;
            } else {
                cout << "    Конец отсортированной части -> вставляем после " << temp->data << endl;
            }
            curr->next = temp->next;
            temp->next = curr;
        }

        cout << "  Отсортировано после: "; printQueue1(sorted);
        curr = next;
    }

    cout << "\n=== ИТОГИ (однонаправленный) ===" << endl;
    cout << "Внешних итераций: " << outer << endl;
    cout << "Внутренних итераций: " << inner << endl;
    cout << "Всего сравнений: " << cmp << endl;
    cout << "Результат: "; printQueue1(sorted);
    return sorted;
}

void destroyQueue1(Node1*& head) {
    while (head) { Node1* t = head; head = head->next; delete t; }
}

// ==========================================
// 3. ОПЕРАЦИИ ДЛЯ ОЧЕРЕДИ НА ДВУНАПРАВЛЕННОМ СПИСКЕ
// ==========================================

Node2* pushBack2(Node2* head, int val) {
    Node2* n = new Node2{val, nullptr, nullptr};
    if (!head) return n;
    Node2* c = head;
    while (c->next) c = c->next;
    c->next = n;
    n->prev = c;
    return head;
}

Node2* pushFront2(Node2* head, int val) {
    Node2* n = new Node2{val, nullptr, head};
    if (head) head->prev = n;
    return n;
}

Node2* popFront2(Node2* head, int& outVal) {
    if (!head) { cout << "Очередь пуста!" << endl; return nullptr; }
    outVal = head->data;
    Node2* t = head;
    head = head->next;
    if (head) head->prev = nullptr;
    delete t;
    return head;
}

Node2* addIndex2(Node2* head, int val, int index) {
    if (index < 0) { cout << "Некорректный индекс!" << endl; return head; }
    if (index == 0) return pushFront2(head, val);
    Node2* c = head;
    for (int i = 0; i < index - 1 && c; i++) c = c->next;
    if (!c) { cout << "Индекс вне диапазона!" << endl; return head; }
    Node2* n = new Node2{val, c, c->next};
    if (c->next) c->next->prev = n;
    c->next = n;
    return head;
}

Node2* addBefore2(Node2* head, int target, int val) {
    Node2* c = head;
    while (c && c->data != target) c = c->next;
    if (!c) { cout << "Элемент " << target << " не найден!" << endl; return head; }
    if (c == head) return pushFront2(head, val);
    Node2* n = new Node2{val, c->prev, c};
    c->prev->next = n;
    c->prev = n;
    return head;
}

Node2* addAfter2(Node2* head, int target, int val) {
    Node2* c = head;
    while (c && c->data != target) c = c->next;
    if (!c) { cout << "Элемент " << target << " не найден!" << endl; return head; }
    Node2* n = new Node2{val, c, c->next};
    if (c->next) c->next->prev = n;
    c->next = n;
    return head;
}

Node2* removeKFromIndex2(Node2* head, int index, int k) {
    if (!head) { cout << "Очередь пуста!" << endl; return nullptr; }
    if (index < 0 || k < 0) { cout << "Некорректные параметры!" << endl; return head; }
    Node2* c = head;
    for (int i = 0; i < index && c; i++) c = c->next;
    if (!c) { cout << "Индекс вне диапазона!" << endl; return head; }
    for (int i = 0; i < k && c; i++) {
        Node2* nextNode = c->next;
        if (c->prev) c->prev->next = c->next; else head = c->next;
        if (c->next) c->next->prev = c->prev;
        delete c;
        c = nextNode;
    }
    return head;
}

Node2* insertKFromIndex2(Node2* head, int index, int k) {
    if (index < 0 || k < 0) { cout << "Некорректные параметры!" << endl; return head; }
    for (int i = 0; i < k; i++) {
        int v; cout << "  Введите значение #" << (i + 1) << ": "; cin >> v;
        while (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); cout << "Ошибка! Повторите: "; cin >> v; }
        head = addIndex2(head, v, index + i);
    }
    return head;
}

// ============================================================
// СОРТИРОВКА ВСТАВКАМИ (двунаправленный) — с трассировкой
// ============================================================
Node2* sortQueue2(Node2* head, bool ascending = true) {
    cout << "\n=== СОРТИРОВКА ВСТАВКАМИ (двунаправленный) ===" << endl;
    cout << "Порядок: " << (ascending ? "по возрастанию" : "по убыванию") << endl;
    cout << "Исходная очередь: "; printQueue2(head);

    if (!head || !head->next) {
        cout << "Слишком короткая — сортировка не требуется. Итераций: 0" << endl;
        return head;
    }

    Node2* sorted = nullptr;
    Node2* curr = head;
    int outer = 0, inner = 0, cmp = 0;

    while (curr) {
        outer++;
        Node2* next = curr->next;

        cout << "\n--- Внешняя итерация #" << outer << " ---" << endl;
        cout << "  Берём узел: " << curr->data << endl;
        cout << "  Отсортировано до: "; printQueue2(sorted);

        bool before = (!sorted) || (ascending ? (sorted->data >= curr->data)
                                             : (sorted->data <= curr->data));
        if (before) {
            cmp++;
            cout << "  Сравнение: " << curr->data << " " << (ascending ? ">=" : "<=") << " "
                 << (sorted ? to_string(sorted->data) : "пусто")
                 << " -> вставляем в НАЧАЛО" << endl;
            curr->prev = nullptr;
            curr->next = sorted;
            if (sorted) sorted->prev = curr;
            sorted = curr;
        } else {
            Node2* temp = sorted;
            cout << "  Ищем место для " << curr->data << ":" << endl;
            while (temp->next && (ascending ? (temp->next->data < curr->data)
                                            : (temp->next->data > curr->data))) {
                inner++; cmp++;
                cout << "    Внутр. итерация #" << inner << ": " << temp->next->data
                     << " " << (ascending ? "<" : ">") << " " << curr->data
                     << " -> идём дальше" << endl;
                temp = temp->next;
            }
            if (temp->next) {
                cmp++;
                cout << "    Сравнение: " << temp->next->data << " "
                     << (ascending ? ">=" : "<=") << " " << curr->data
                     << " -> место после " << temp->data << endl;
            } else {
                cout << "    Конец отсортированной части -> вставляем после " << temp->data << endl;
            }
            curr->prev = temp;
            curr->next = temp->next;
            if (temp->next) temp->next->prev = curr;
            temp->next = curr;
        }

        cout << "  Отсортировано после: "; printQueue2(sorted);
        curr = next;
    }

    cout << "\n=== ИТОГИ (двунаправленный) ===" << endl;
    cout << "Внешних итераций: " << outer << endl;
    cout << "Внутренних итераций: " << inner << endl;
    cout << "Всего сравнений: " << cmp << endl;
    cout << "Результат: "; printQueue2(sorted);
    return sorted;
}

void destroyQueue2(Node2*& head) {
    while (head) { Node2* t = head; head = head->next; delete t; }
}

// ==========================================
// 4. ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ВВОДА
// ==========================================

int readInt(const string& prompt) {
    int x; cout << prompt; cin >> x;
    while (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); cout << "Ошибка! Повторите: "; cin >> x; }
    return x;
}

bool readSortOrder() {
    int c; cout << "Сортировка: 1 - по возрастанию, 2 - по убыванию: "; cin >> c;
    while (cin.fail() || (c != 1 && c != 2)) { cin.clear(); cin.ignore(10000, '\n'); cout << "Введите 1 или 2: "; cin >> c; }
    return c == 1;
}

// ==========================================
// 5. ГЛАВНАЯ ФУНКЦИЯ
// ==========================================

int main() {
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, ".UTF8");

    cout << "========================================================" << endl;
    cout << "   ЛАБОРАТОРНАЯ РАБОТА №11. ОЧЕРЕДИ" << endl;
    cout << "========================================================" << endl;

    // ---------- ОЧЕРЕДЬ НА ОДНОНАПРАВЛЕННОМ СПИСКЕ ----------
    cout << "\n>>> ОЧЕРЕДЬ НА ОДНОНАПРАВЛЕННОМ СПИСКЕ <<<" << endl;
    Node1* head1 = nullptr;

    int n = readInt("Сколько элементов добавить (push_back): ");
    for (int i = 0; i < n; i++) head1 = pushBack1(head1, readInt("  Элемент #" + to_string(i + 1) + ": "));
    cout << "Очередь: "; printQueue1(head1);

    cout << "\n--- push_front ---" << endl;
    head1 = pushFront1(head1, readInt("Введите значение: "));
    cout << "Результат: "; printQueue1(head1);

    cout << "\n--- push_back ---" << endl;
    head1 = pushBack1(head1, readInt("Введите значение: "));
    cout << "Результат: "; printQueue1(head1);

    cout << "\n--- Добавление по индексу ---" << endl;
    int idx = readInt("Индекс (0-based): ");
    head1 = addIndex1(head1, readInt("Значение: "), idx);
    cout << "Результат: "; printQueue1(head1);

    cout << "\n--- Добавление ПЕРЕД ---" << endl;
    int target = readInt("Перед каким элементом: ");
    head1 = addBefore1(head1, target, readInt("Новое значение: "));
    cout << "Результат: "; printQueue1(head1);

    cout << "\n--- Добавление ПОСЛЕ ---" << endl;
    target = readInt("После какого элемента: ");
    head1 = addAfter1(head1, target, readInt("Новое значение: "));
    cout << "Результат: "; printQueue1(head1);

    cout << "\n--- Удаление k элементов с индекса ---" << endl;
    idx = readInt("Индекс начала удаления: ");
    int k = readInt("Количество: ");
    head1 = removeKFromIndex1(head1, idx, k);
    cout << "Результат: "; printQueue1(head1);

    cout << "\n--- Вставка k элементов с индекса ---" << endl;
    idx = readInt("Индекс вставки: ");
    k = readInt("Количество: ");
    head1 = insertKFromIndex1(head1, idx, k);
    cout << "Результат: "; printQueue1(head1);

    cout << "\n--- Сортировка вставками ---" << endl;
    head1 = sortQueue1(head1, readSortOrder());

    cout << "\n--- pop_front ---" << endl;
    int popped = 0;
    head1 = popFront1(head1, popped);
    cout << "Извлечено: " << popped << endl;
    cout << "Очередь: "; printQueue1(head1);

    destroyQueue1(head1);
    cout << "Очередь удалена." << endl;

    // ---------- ОЧЕРЕДЬ НА ДВУНАПРАВЛЕННОМ СПИСКЕ ----------
    cout << "\n>>> ОЧЕРЕДЬ НА ДВУНАПРАВЛЕННОМ СПИСКЕ <<<" << endl;
    Node2* head2 = nullptr;

    n = readInt("Сколько элементов добавить (push_back): ");
    for (int i = 0; i < n; i++) head2 = pushBack2(head2, readInt("  Элемент #" + to_string(i + 1) + ": "));
    cout << "Очередь: "; printQueue2(head2);

    cout << "\n--- push_front ---" << endl;
    head2 = pushFront2(head2, readInt("Введите значение: "));
    cout << "Результат: "; printQueue2(head2);

    cout << "\n--- push_back ---" << endl;
    head2 = pushBack2(head2, readInt("Введите значение: "));
    cout << "Результат: "; printQueue2(head2);

    cout << "\n--- Добавление по индексу ---" << endl;
    idx = readInt("Индекс (0-based): ");
    head2 = addIndex2(head2, readInt("Значение: "), idx);
    cout << "Результат: "; printQueue2(head2);

    cout << "\n--- Добавление ПЕРЕД ---" << endl;
    target = readInt("Перед каким элементом: ");
    head2 = addBefore2(head2, target, readInt("Новое значение: "));
    cout << "Результат: "; printQueue2(head2);

    cout << "\n--- Добавление ПОСЛЕ ---" << endl;
    target = readInt("После какого элемента: ");
    head2 = addAfter2(head2, target, readInt("Новое значение: "));
    cout << "Результат: "; printQueue2(head2);

    cout << "\n--- Удаление k элементов с индекса ---" << endl;
    idx = readInt("Индекс начала удаления: ");
    k = readInt("Количество: ");
    head2 = removeKFromIndex2(head2, idx, k);
    cout << "Результат: "; printQueue2(head2);

    cout << "\n--- Вставка k элементов с индекса ---" << endl;
    idx = readInt("Индекс вставки: ");
    k = readInt("Количество: ");
    head2 = insertKFromIndex2(head2, idx, k);
    cout << "Результат: "; printQueue2(head2);

    cout << "\n--- Сортировка вставками ---" << endl;
    head2 = sortQueue2(head2, readSortOrder());

    cout << "\n--- pop_front ---" << endl;
    head2 = popFront2(head2, popped);
    cout << "Извлечено: " << popped << endl;
    cout << "Очередь: "; printQueue2(head2);

    destroyQueue2(head2);
    cout << "Очередь удалена." << endl;

    cout << "\n=== ПРОГРАММА ЗАВЕРШЕНА ===" << endl;
    return 0;
}