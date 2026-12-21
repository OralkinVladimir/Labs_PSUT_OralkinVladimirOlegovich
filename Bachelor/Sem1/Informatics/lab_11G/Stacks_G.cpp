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
// ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ (Печать стека)
// ==========================================

void printStack1(Node1* top) {
    if (!top) { cout << "[Стек пуст]" << endl; return; }
    for (Node1* c = top; c; c = c->next) cout << c->data << " ";
    cout << endl;
}

void printStack2(Node2* top) {
    if (!top) { cout << "[Стек пуст]" << endl; return; }
    for (Node2* c = top; c; c = c->next) cout << c->data << " ";
    cout << endl;
}

// ==========================================
// 2. ОПЕРАЦИИ ДЛЯ СТЕКА НА ОДНОНАПРАВЛЕННОМ СПИСКЕ
// ==========================================

// push — добавление в вершину (начало) стека
Node1* push1(Node1* top, int val) { return new Node1{val, top}; }

// pop — извлечение вершины (начала) стека
Node1* pop1(Node1* top, int& outVal) {
    if (!top) { cout << "Стек пуст!" << endl; return nullptr; }
    outVal = top->data;
    Node1* t = top; top = top->next; delete t;
    return top;
}

// Добавление в основание стека (в конец списка)
Node1* addLast1(Node1* top, int val) {
    Node1* n = new Node1{val, nullptr};
    if (!top) return n;
    Node1* c = top;
    while (c->next) c = c->next;
    c->next = n;
    return top;
}

// Добавление по индексу (0 — вершина стека)
Node1* addIndex1(Node1* top, int val, int index) {
    if (index < 0) { cout << "Некорректный индекс!" << endl; return top; }
    if (index == 0) return push1(top, val);
    Node1* c = top;
    for (int i = 0; i < index - 1 && c; i++) c = c->next;
    if (!c) { cout << "Индекс вне диапазона!" << endl; return top; }
    c->next = new Node1{val, c->next};
    return top;
}

// Добавление перед заданным элементом (по значению)
Node1* addBefore1(Node1* top, int target, int val) {
    if (!top) { cout << "Стек пуст!" << endl; return nullptr; }
    if (top->data == target) return push1(top, val);
    Node1* c = top;
    while (c->next && c->next->data != target) c = c->next;
    if (c->next) c->next = new Node1{val, c->next};
    else cout << "Элемент " << target << " не найден!" << endl;
    return top;
}

// Добавление после заданного элемента (по значению)
Node1* addAfter1(Node1* top, int target, int val) {
    Node1* c = top;
    while (c && c->data != target) c = c->next;
    if (c) c->next = new Node1{val, c->next};
    else cout << "Элемент " << target << " не найден!" << endl;
    return top;
}

// Удаление k элементов с заданного индекса
Node1* removeKFromIndex1(Node1* top, int index, int k) {
    if (!top) { cout << "Стек пуст!" << endl; return nullptr; }
    if (index < 0 || k < 0) { cout << "Некорректные параметры!" << endl; return top; }
    if (index == 0) {
        for (int i = 0; i < k && top; i++) { Node1* t = top; top = top->next; delete t; }
        return top;
    }
    Node1* c = top;
    for (int i = 0; i < index - 1 && c; i++) c = c->next;
    if (!c) { cout << "Индекс вне диапазона!" << endl; return top; }
    for (int i = 0; i < k && c->next; i++) { Node1* t = c->next; c->next = t->next; delete t; }
    return top;
}

// Добавление k новых элементов, начиная с заданного индекса
Node1* insertKFromIndex1(Node1* top, int index, int k) {
    if (index < 0 || k < 0) { cout << "Некорректные параметры!" << endl; return top; }
    for (int i = 0; i < k; i++) {
        int v;
        cout << "  Введите значение для вставляемого элемента #" << (i + 1) << ": ";
        cin >> v;
        while (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); cout << "Ошибка ввода! Повторите: "; cin >> v; }
        top = addIndex1(top, v, index + i);
    }
    return top;
}

// ============================================================
// СОРТИРОВКА ВСТАВКАМИ (однонаправленный стек) — пошаговый вывод
// ============================================================
Node1* sortStack1(Node1* top, bool ascending = true) {
    cout << "\n╔══════════════════════════════════════════════════════════╗" << endl;
    cout << "║   СОРТИРОВКА ВСТАВКАМИ (стек на однонаправленном списке) ║" << endl;
    cout << "╚══════════════════════════════════════════════════════════╝" << endl;
    cout << "Порядок сортировки: " << (ascending ? "по возрастанию" : "по убыванию") << endl;
    cout << "Исходный стек (от вершины к основанию): "; printStack1(top);

    if (!top || !top->next) {
        cout << "Стек слишком короткий — сортировка не требуется. Итераций: 0" << endl;
        return top;
    }

    Node1* sorted = nullptr;
    Node1* curr = top;
    int outer = 0, inner = 0, cmp = 0;

    while (curr) {
        outer++;
        Node1* next = curr->next;

        cout << "\n┌──────────────────────────────────────────────────────────┐" << endl;
        cout << "│ ШАГ " << outer << ": берём из стека узел [" << curr->data << "]" << endl;
        cout << "└──────────────────────────────────────────────────────────┘" << endl;
        cout << "  Отсортированная часть ДО вставки:" << endl;
        cout << "    "; printStack1(sorted);

        bool before = (!sorted) || (ascending ? (sorted->data >= curr->data)
                                             : (sorted->data <= curr->data));
        if (before) {
            cmp++;
            cout << "  ▸ Сравнение: " << curr->data << " " << (ascending ? ">=" : "<=") << " "
                 << (sorted ? to_string(sorted->data) : "пусто")
                 << "  →  вставляем в НАЧАЛО (вершину)" << endl;
            curr->next = sorted;
            sorted = curr;
        } else {
            Node1* temp = sorted;
            cout << "  ▸ Ищем место для [" << curr->data << "]:" << endl;
            while (temp->next && (ascending ? (temp->next->data < curr->data)
                                            : (temp->next->data > curr->data))) {
                inner++; cmp++;
                cout << "      • Внутренняя итерация #" << inner << ": "
                     << temp->next->data << " " << (ascending ? "<" : ">") << " " << curr->data
                     << "  →  идём дальше" << endl;
                temp = temp->next;
            }
            if (temp->next) {
                cmp++;
                cout << "      • Сравнение: " << temp->next->data << " "
                     << (ascending ? ">=" : "<=") << " " << curr->data
                     << "  →  место найдено после [" << temp->data << "]" << endl;
            } else {
                cout << "      • Достигнуто основание отсортированной части"
                     << "  →  вставляем после [" << temp->data << "]" << endl;
            }
            curr->next = temp->next;
            temp->next = curr;
        }

        cout << "  Отсортированная часть ПОСЛЕ вставки:" << endl;
        cout << "    "; printStack1(sorted);
        curr = next;
    }

    cout << "\n╔══════════════════════════════════════════════════════════╗" << endl;
    cout << "║   ИТОГИ СОРТИРОВКИ (однонаправленный стек)               ║" << endl;
    cout << "╠══════════════════════════════════════════════════════════╣" << endl;
    cout << "║  Внешних итераций (взятие узлов):          " << outer << endl;
    cout << "║  Внутренних итераций (проход по части):    " << inner << endl;
    cout << "║  Всего сравнений:                          " << cmp << endl;
    cout << "╚══════════════════════════════════════════════════════════╝" << endl;
    cout << "Результат (от вершины к основанию): "; printStack1(sorted);
    return sorted;
}

void destroyStack1(Node1*& top) {
    while (top) { Node1* t = top; top = top->next; delete t; }
}

// ==========================================
// 3. ОПЕРАЦИИ ДЛЯ СТЕКА НА ДВУНАПРАВЛЕННОМ СПИСКЕ
// ==========================================

Node2* push2(Node2* top, int val) {
    Node2* n = new Node2{val, nullptr, top};
    if (top) top->prev = n;
    return n;
}

Node2* pop2(Node2* top, int& outVal) {
    if (!top) { cout << "Стек пуст!" << endl; return nullptr; }
    outVal = top->data;
    Node2* t = top; top = top->next;
    if (top) top->prev = nullptr;
    delete t;
    return top;
}

Node2* addLast2(Node2* top, int val) {
    Node2* n = new Node2{val, nullptr, nullptr};
    if (!top) return n;
    Node2* c = top;
    while (c->next) c = c->next;
    c->next = n; n->prev = c;
    return top;
}

Node2* addIndex2(Node2* top, int val, int index) {
    if (index < 0) { cout << "Некорректный индекс!" << endl; return top; }
    if (index == 0) return push2(top, val);
    Node2* c = top;
    for (int i = 0; i < index - 1 && c; i++) c = c->next;
    if (!c) { cout << "Индекс вне диапазона!" << endl; return top; }
    Node2* n = new Node2{val, c, c->next};
    if (c->next) c->next->prev = n;
    c->next = n;
    return top;
}

Node2* addBefore2(Node2* top, int target, int val) {
    Node2* c = top;
    while (c && c->data != target) c = c->next;
    if (!c) { cout << "Элемент " << target << " не найден!" << endl; return top; }
    if (c == top) return push2(top, val);
    Node2* n = new Node2{val, c->prev, c};
    c->prev->next = n;
    c->prev = n;
    return top;
}

Node2* addAfter2(Node2* top, int target, int val) {
    Node2* c = top;
    while (c && c->data != target) c = c->next;
    if (!c) { cout << "Элемент " << target << " не найден!" << endl; return top; }
    Node2* n = new Node2{val, c, c->next};
    if (c->next) c->next->prev = n;
    c->next = n;
    return top;
}

Node2* removeKFromIndex2(Node2* top, int index, int k) {
    if (!top) { cout << "Стек пуст!" << endl; return nullptr; }
    if (index < 0 || k < 0) { cout << "Некорректные параметры!" << endl; return top; }
    Node2* c = top;
    for (int i = 0; i < index && c; i++) c = c->next;
    if (!c) { cout << "Индекс вне диапазона!" << endl; return top; }
    for (int i = 0; i < k && c; i++) {
        Node2* nextNode = c->next;
        if (c->prev) c->prev->next = c->next; else top = c->next;
        if (c->next) c->next->prev = c->prev;
        delete c;
        c = nextNode;
    }
    return top;
}

Node2* insertKFromIndex2(Node2* top, int index, int k) {
    if (index < 0 || k < 0) { cout << "Некорректные параметры!" << endl; return top; }
    for (int i = 0; i < k; i++) {
        int v;
        cout << "  Введите значение для вставляемого элемента #" << (i + 1) << ": ";
        cin >> v;
        while (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); cout << "Ошибка ввода! Повторите: "; cin >> v; }
        top = addIndex2(top, v, index + i);
    }
    return top;
}

// ============================================================
// СОРТИРОВКА ВСТАВКАМИ (двунаправленный стек) — пошаговый вывод
// ============================================================
Node2* sortStack2(Node2* top, bool ascending = true) {
    cout << "\n╔══════════════════════════════════════════════════════════╗" << endl;
    cout << "║   СОРТИРОВКА ВСТАВКАМИ (стек на двунаправленном списке)  ║" << endl;
    cout << "╚══════════════════════════════════════════════════════════╝" << endl;
    cout << "Порядок сортировки: " << (ascending ? "по возрастанию" : "по убыванию") << endl;
    cout << "Исходный стек (от вершины к основанию): "; printStack2(top);

    if (!top || !top->next) {
        cout << "Стек слишком короткий — сортировка не требуется. Итераций: 0" << endl;
        return top;
    }

    Node2* sorted = nullptr;
    Node2* curr = top;
    int outer = 0, inner = 0, cmp = 0;

    while (curr) {
        outer++;
        Node2* next = curr->next;

        cout << "\n┌──────────────────────────────────────────────────────────┐" << endl;
        cout << "│ ШАГ " << outer << ": берём из стека узел [" << curr->data << "]" << endl;
        cout << "└──────────────────────────────────────────────────────────┘" << endl;
        cout << "  Отсортированная часть ДО вставки:" << endl;
        cout << "    "; printStack2(sorted);

        bool before = (!sorted) || (ascending ? (sorted->data >= curr->data)
                                             : (sorted->data <= curr->data));
        if (before) {
            cmp++;
            cout << "  ▸ Сравнение: " << curr->data << " " << (ascending ? ">=" : "<=") << " "
                 << (sorted ? to_string(sorted->data) : "пусто")
                 << "  →  вставляем в НАЧАЛО (вершину)" << endl;
            curr->prev = nullptr;
            curr->next = sorted;
            if (sorted) sorted->prev = curr;
            sorted = curr;
        } else {
            Node2* temp = sorted;
            cout << "  ▸ Ищем место для [" << curr->data << "]:" << endl;
            while (temp->next && (ascending ? (temp->next->data < curr->data)
                                            : (temp->next->data > curr->data))) {
                inner++; cmp++;
                cout << "      • Внутренняя итерация #" << inner << ": "
                     << temp->next->data << " " << (ascending ? "<" : ">") << " " << curr->data
                     << "  →  идём дальше" << endl;
                temp = temp->next;
            }
            if (temp->next) {
                cmp++;
                cout << "      • Сравнение: " << temp->next->data << " "
                     << (ascending ? ">=" : "<=") << " " << curr->data
                     << "  →  место найдено после [" << temp->data << "]" << endl;
            } else {
                cout << "      • Достигнуто основание отсортированной части"
                     << "  →  вставляем после [" << temp->data << "]" << endl;
            }
            curr->prev = temp;
            curr->next = temp->next;
            if (temp->next) temp->next->prev = curr;
            temp->next = curr;
        }

        cout << "  Отсортированная часть ПОСЛЕ вставки:" << endl;
        cout << "    "; printStack2(sorted);
        curr = next;
    }

    cout << "\n╔══════════════════════════════════════════════════════════╗" << endl;
    cout << "║   ИТОГИ СОРТИРОВКИ (двунаправленный стек)                ║" << endl;
    cout << "╠══════════════════════════════════════════════════════════╣" << endl;
    cout << "║  Внешних итераций (взятие узлов):          " << outer << endl;
    cout << "║  Внутренних итераций (проход по части):    " << inner << endl;
    cout << "║  Всего сравнений:                          " << cmp << endl;
    cout << "╚══════════════════════════════════════════════════════════╝" << endl;
    cout << "Результат (от вершины к основанию): "; printStack2(sorted);
    return sorted;
}

void destroyStack2(Node2*& top) {
    while (top) { Node2* t = top; top = top->next; delete t; }
}

// ==========================================
// 4. ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ВВОДА (русские подсказки)
// ==========================================

int readInt(const string& prompt) {
    int x; cout << prompt; cin >> x;
    while (cin.fail()) { cin.clear(); cin.ignore(10000, '\n'); cout << "Ошибка ввода! Повторите: "; cin >> x; }
    return x;
}

bool readSortOrder() {
    int c;
    cout << "Выберите порядок сортировки: 1 — по возрастанию, 2 — по убыванию: ";
    cin >> c;
    while (cin.fail() || (c != 1 && c != 2)) {
        cin.clear(); cin.ignore(10000, '\n');
        cout << "Ошибка! Введите 1 (по возрастанию) или 2 (по убыванию): ";
        cin >> c;
    }
    return c == 1;
}

// ==========================================
// 5. ГЛАВНАЯ ФУНКЦИЯ
// ==========================================

int main() {
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, ".UTF8");

    cout << "============================================================" << endl;
    cout << "   ЛАБОРАТОРНАЯ РАБОТА №11. СТЕКИ" << endl;
    cout << "============================================================" << endl;

    // ---------- СТЕК НА ОДНОНАПРАВЛЕННОМ СПИСКЕ ----------
    cout << "\n>>> РАБОТА СО СТЕКОМ НА ОДНОНАПРАВЛЕННОМ СПИСКЕ <<<" << endl;
    cout << "(вершина стека — первый элемент при выводе)" << endl;

    Node1* top1 = nullptr;

    int n = readInt("Сколько элементов добавить в стек (push): ");
    for (int i = 0; i < n; i++) {
        top1 = push1(top1, readInt("  Введите элемент #" + to_string(i + 1) + ": "));
    }
    cout << "Текущий стек (от вершины к основанию): ";
    printStack1(top1);

    cout << "\n--- Добавление в вершину (push) ---" << endl;
    top1 = push1(top1, readInt("Введите значение для добавления в вершину: "));
    cout << "Результат: "; printStack1(top1);

    cout << "\n--- Добавление в основание стека ---" << endl;
    top1 = addLast1(top1, readInt("Введите значение для добавления в основание: "));
    cout << "Результат: "; printStack1(top1);

    cout << "\n--- Добавление по индексу (0 — вершина) ---" << endl;
    int idx = readInt("Введите индекс (0-based, 0 — вершина): ");
    top1 = addIndex1(top1, readInt("Введите значение: "), idx);
    cout << "Результат: "; printStack1(top1);

    cout << "\n--- Добавление ПЕРЕД заданным элементом ---" << endl;
    int target = readInt("Введите значение элемента, перед которым вставить: ");
    top1 = addBefore1(top1, target, readInt("Введите новое значение: "));
    cout << "Результат: "; printStack1(top1);

    cout << "\n--- Добавление ПОСЛЕ заданного элемента ---" << endl;
    target = readInt("Введите значение элемента, после которого вставить: ");
    top1 = addAfter1(top1, target, readInt("Введите новое значение: "));
    cout << "Результат: "; printStack1(top1);

    cout << "\n--- Удаление k элементов с индекса ---" << endl;
    idx = readInt("Введите индекс начала удаления: ");
    int k = readInt("Введите количество удаляемых элементов: ");
    top1 = removeKFromIndex1(top1, idx, k);
    cout << "Результат: "; printStack1(top1);

    cout << "\n--- Вставка k элементов с индекса ---" << endl;
    idx = readInt("Введите индекс, с которого вставлять: ");
    k = readInt("Введите количество вставляемых элементов: ");
    top1 = insertKFromIndex1(top1, idx, k);
    cout << "Результат: "; printStack1(top1);

    cout << "\n--- Сортировка вставками ---" << endl;
    top1 = sortStack1(top1, readSortOrder());

    cout << "\n--- Извлечение вершины (pop) ---" << endl;
    int popped = 0;
    top1 = pop1(top1, popped);
    cout << "Извлечено из вершины: " << popped << endl;
    cout << "Стек после pop: "; printStack1(top1);

    destroyStack1(top1);
    cout << "Стек на однонаправленном списке удалён." << endl;

    // ---------- СТЕК НА ДВУНАПРАВЛЕННОМ СПИСКЕ ----------
    cout << "\n>>> РАБОТА СО СТЕКОМ НА ДВУНАПРАВЛЕННОМ СПИСКЕ <<<" << endl;
    cout << "(вершина стека — первый элемент при выводе)" << endl;

    Node2* top2 = nullptr;

    n = readInt("Сколько элементов добавить в стек (push): ");
    for (int i = 0; i < n; i++) {
        top2 = push2(top2, readInt("  Введите элемент #" + to_string(i + 1) + ": "));
    }
    cout << "Текущий стек (от вершины к основанию): ";
    printStack2(top2);

    cout << "\n--- Добавление в вершину (push) ---" << endl;
    top2 = push2(top2, readInt("Введите значение для добавления в вершину: "));
    cout << "Результат: "; printStack2(top2);

    cout << "\n--- Добавление в основание стека ---" << endl;
    top2 = addLast2(top2, readInt("Введите значение для добавления в основание: "));
    cout << "Результат: "; printStack2(top2);

    cout << "\n--- Добавление по индексу (0 — вершина) ---" << endl;
    idx = readInt("Введите индекс (0-based, 0 — вершина): ");
    top2 = addIndex2(top2, readInt("Введите значение: "), idx);
    cout << "Результат: "; printStack2(top2);

    cout << "\n--- Добавление ПЕРЕД заданным элементом ---" << endl;
    target = readInt("Введите значение элемента, перед которым вставить: ");
    top2 = addBefore2(top2, target, readInt("Введите новое значение: "));
    cout << "Результат: "; printStack2(top2);

    cout << "\n--- Добавление ПОСЛЕ заданного элемента ---" << endl;
    target = readInt("Введите значение элемента, после которого вставить: ");
    top2 = addAfter2(top2, target, readInt("Введите новое значение: "));
    cout << "Результат: "; printStack2(top2);

    cout << "\n--- Удаление k элементов с индекса ---" << endl;
    idx = readInt("Введите индекс начала удаления: ");
    k = readInt("Введите количество удаляемых элементов: ");
    top2 = removeKFromIndex2(top2, idx, k);
    cout << "Результат: "; printStack2(top2);

    cout << "\n--- Вставка k элементов с индекса ---" << endl;
    idx = readInt("Введите индекс, с которого вставлять: ");
    k = readInt("Введите количество вставляемых элементов: ");
    top2 = insertKFromIndex2(top2, idx, k);
    cout << "Результат: "; printStack2(top2);

    cout << "\n--- Сортировка вставками ---" << endl;
    top2 = sortStack2(top2, readSortOrder());

    cout << "\n--- Извлечение вершины (pop) ---" << endl;
    top2 = pop2(top2, popped);
    cout << "Извлечено из вершины: " << popped << endl;
    cout << "Стек после pop: "; printStack2(top2);

    destroyStack2(top2);
    cout << "Стек на двунаправленном списке удалён." << endl;

    cout << "\n=== ПРОГРАММА ЗАВЕРШЕНА ===" << endl;
    return 0;
}