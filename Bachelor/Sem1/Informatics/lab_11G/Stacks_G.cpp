#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

// ==========================================
// 1. СТРУКТУРЫ ДАННЫХ
// ==========================================

// Узел однонаправленного списка (основа стека №1)
struct Node1
{
    int data;
    Node1* next;
};

// Узел двунаправленного списка (основа стека №2)
struct Node2
{
    int data;
    Node2* prev;
    Node2* next;
};

// ==========================================
// ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ (Печать)
// ==========================================

// Печать стека на однонаправленном списке (от вершины к основанию)
void printStack1(Node1* top)
{
    if (!top)
    {
        cout << "[Стек пуст]" << endl;
        return;
    }

    Node1* curr = top;
    while (curr)
    {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << endl;
}

// Печать стека на двунаправленном списке (от вершины к основанию)
void printStack2(Node2* top)
{
    if (!top)
    {
        cout << "[Стек пуст]" << endl;
        return;
    }

    Node2* curr = top;
    while (curr)
    {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << endl;
}

// ==========================================
// 2. ОПЕРАЦИИ ДЛЯ СТЕКА НА ОДНОНАПРАВЛЕННОМ СПИСКЕ (Node1)
// ==========================================

// push — добавление в вершину (начало)
Node1* push1(Node1* top, int val)
{
    return new Node1{val, top};
}

// pop — удаление вершины (начала)
Node1* pop1(Node1* top, int& outVal)
{
    if (!top)
    {
        cout << "Стек пуст!" << endl;
        return nullptr;
    }

    outVal = top->data;
    Node1* temp = top;
    top = top->next;
    delete temp;
    return top;
}

// Добавление в конец (в основание стека)
Node1* addLast1(Node1* top, int val)
{
    Node1* newNode = new Node1{val, nullptr};
    if (!top)
    {
        return newNode;
    }

    Node1* curr = top;
    while (curr->next)
    {
        curr = curr->next;
    }
    curr->next = newNode;
    return top;
}

// Добавление по индексу (0-based, 0 — вершина)
Node1* addIndex1(Node1* top, int val, int index)
{
    if (index < 0)
    {
        cout << "Некорректный индекс!" << endl;
        return top;
    }

    if (index == 0)
    {
        return push1(top, val);
    }

    Node1* curr = top;
    for (int i = 0; i < index - 1 && curr; i++)
    {
        curr = curr->next;
    }

    if (!curr)
    {
        cout << "Индекс вне диапазона!" << endl;
        return top;
    }

    Node1* newNode = new Node1{val, curr->next};
    curr->next = newNode;
    return top;
}

// Добавление перед заданным элементом (по значению)
Node1* addBefore1(Node1* top, int target, int val)
{
    if (!top)
    {
        cout << "Стек пуст!" << endl;
        return nullptr;
    }

    if (top->data == target)
    {
        return push1(top, val);
    }

    Node1* curr = top;
    while (curr->next && curr->next->data != target)
    {
        curr = curr->next;
    }

    if (curr->next)
    {
        Node1* newNode = new Node1{val, curr->next};
        curr->next = newNode;
    }
    else
    {
        cout << "Элемент " << target << " не найден!" << endl;
    }

    return top;
}

// Добавление после заданного элемента (по значению)
Node1* addAfter1(Node1* top, int target, int val)
{
    Node1* curr = top;
    while (curr && curr->data != target)
    {
        curr = curr->next;
    }

    if (curr)
    {
        Node1* newNode = new Node1{val, curr->next};
        curr->next = newNode;
    }
    else
    {
        cout << "Элемент " << target << " не найден!" << endl;
    }

    return top;
}

// Удаление k элементов с заданного индекса
Node1* removeKFromIndex1(Node1* top, int index, int k)
{
    if (!top)
    {
        cout << "Стек пуст!" << endl;
        return nullptr;
    }

    if (index < 0 || k < 0)
    {
        cout << "Некорректные параметры!" << endl;
        return top;
    }

    if (index == 0)
    {
        for (int i = 0; i < k && top; i++)
        {
            Node1* temp = top;
            top = top->next;
            delete temp;
        }
        return top;
    }

    Node1* curr = top;
    for (int i = 0; i < index - 1 && curr; i++)
    {
        curr = curr->next;
    }

    if (!curr)
    {
        cout << "Индекс вне диапазона!" << endl;
        return top;
    }

    for (int i = 0; i < k && curr->next; i++)
    {
        Node1* temp = curr->next;
        curr->next = temp->next;
        delete temp;
    }

    return top;
}

// Добавление k новых элементов, начиная с заданного индекса
Node1* insertKFromIndex1(Node1* top, int index, int k)
{
    if (index < 0 || k < 0)
    {
        cout << "Некорректные параметры!" << endl;
        return top;
    }

    for (int i = 0; i < k; i++)
    {
        int v = 0;
        cout << "  Введите значение для вставляемого элемента #" << (i + 1) << ": ";
        cin >> v;

        while (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Ошибка ввода! Повторите: ";
            cin >> v;
        }

        top = addIndex1(top, v, index + i);
    }

    return top;
}

// Сортировка вставками (ascending = true — по возрастанию)
Node1* sortStack1(Node1* top, bool ascending = true)
{
    if (!top || !top->next)
    {
        return top;
    }

    Node1* sorted = nullptr;
    Node1* curr = top;

    while (curr)
    {
        Node1* next = curr->next;
        bool placeBefore = (!sorted) || (ascending ? (sorted->data >= curr->data)
                                                    : (sorted->data <= curr->data));

        if (placeBefore)
        {
            curr->next = sorted;
            sorted = curr;
        }
        else
        {
            Node1* temp = sorted;
            while (temp->next && (ascending ? (temp->next->data < curr->data)
                                            : (temp->next->data > curr->data)))
            {
                temp = temp->next;
            }
            curr->next = temp->next;
            temp->next = curr;
        }

        curr = next;
    }

    return sorted;
}

// Удаление стека
void destroyStack1(Node1*& top)
{
    while (top)
    {
        Node1* temp = top;
        top = top->next;
        delete temp;
    }
}

// ==========================================
// 3. ОПЕРАЦИИ ДЛЯ СТЕКА НА ДВУНАПРАВЛЕННОМ СПИСКЕ (Node2)
// ==========================================

// push — добавление в вершину (начало)
Node2* push2(Node2* top, int val)
{
    Node2* newNode = new Node2{val, nullptr, top};
    if (top)
    {
        top->prev = newNode;
    }
    return newNode;
}

// pop — удаление вершины (начала)
Node2* pop2(Node2* top, int& outVal)
{
    if (!top)
    {
        cout << "Стек пуст!" << endl;
        return nullptr;
    }

    outVal = top->data;
    Node2* temp = top;
    top = top->next;
    if (top)
    {
        top->prev = nullptr;
    }
    delete temp;
    return top;
}

// Добавление в конец (в основание стека)
Node2* addLast2(Node2* top, int val)
{
    Node2* newNode = new Node2{val, nullptr, nullptr};
    if (!top)
    {
        return newNode;
    }

    Node2* curr = top;
    while (curr->next)
    {
        curr = curr->next;
    }
    curr->next = newNode;
    newNode->prev = curr;
    return top;
}

// Добавление по индексу
Node2* addIndex2(Node2* top, int val, int index)
{
    if (index < 0)
    {
        cout << "Некорректный индекс!" << endl;
        return top;
    }

    if (index == 0)
    {
        return push2(top, val);
    }

    Node2* curr = top;
    for (int i = 0; i < index - 1 && curr; i++)
    {
        curr = curr->next;
    }

    if (!curr)
    {
        cout << "Индекс вне диапазона!" << endl;
        return top;
    }

    Node2* newNode = new Node2{val, curr, curr->next};
    if (curr->next)
    {
        curr->next->prev = newNode;
    }
    curr->next = newNode;
    return top;
}

// Добавление перед заданным
Node2* addBefore2(Node2* top, int target, int val)
{
    Node2* curr = top;
    while (curr && curr->data != target)
    {
        curr = curr->next;
    }

    if (!curr)
    {
        cout << "Элемент " << target << " не найден!" << endl;
        return top;
    }

    if (curr == top)
    {
        return push2(top, val);
    }

    Node2* newNode = new Node2{val, curr->prev, curr};
    curr->prev->next = newNode;
    curr->prev = newNode;
    return top;
}

// Добавление после заданного
Node2* addAfter2(Node2* top, int target, int val)
{
    Node2* curr = top;
    while (curr && curr->data != target)
    {
        curr = curr->next;
    }

    if (!curr)
    {
        cout << "Элемент " << target << " не найден!" << endl;
        return top;
    }

    Node2* newNode = new Node2{val, curr, curr->next};
    if (curr->next)
    {
        curr->next->prev = newNode;
    }
    curr->next = newNode;
    return top;
}

// Удаление k элементов с индекса
Node2* removeKFromIndex2(Node2* top, int index, int k)
{
    if (!top)
    {
        cout << "Стек пуст!" << endl;
        return nullptr;
    }

    if (index < 0 || k < 0)
    {
        cout << "Некорректные параметры!" << endl;
        return top;
    }

    Node2* curr = top;
    for (int i = 0; i < index && curr; i++)
    {
        curr = curr->next;
    }

    if (!curr)
    {
        cout << "Индекс вне диапазона!" << endl;
        return top;
    }

    for (int i = 0; i < k && curr; i++)
    {
        Node2* nextNode = curr->next;

        if (curr->prev)
        {
            curr->prev->next = curr->next;
        }
        else
        {
            top = curr->next;
        }

        if (curr->next)
        {
            curr->next->prev = curr->prev;
        }

        delete curr;
        curr = nextNode;
    }

    return top;
}

// Добавление k новых элементов, начиная с заданного индекса
Node2* insertKFromIndex2(Node2* top, int index, int k)
{
    if (index < 0 || k < 0)
    {
        cout << "Некорректные параметры!" << endl;
        return top;
    }

    for (int i = 0; i < k; i++)
    {
        int v = 0;
        cout << "  Введите значение для вставляемого элемента #" << (i + 1) << ": ";
        cin >> v;

        while (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Ошибка ввода! Повторите: ";
            cin >> v;
        }

        top = addIndex2(top, v, index + i);
    }

    return top;
}

// Сортировка вставками
Node2* sortStack2(Node2* top, bool ascending = true)
{
    if (!top || !top->next)
    {
        return top;
    }

    Node2* sorted = nullptr;
    Node2* curr = top;

    while (curr)
    {
        Node2* next = curr->next;
        bool placeBefore = (!sorted) || (ascending ? (sorted->data >= curr->data)
                                                    : (sorted->data <= curr->data));

        if (placeBefore)
        {
            curr->prev = nullptr;
            curr->next = sorted;
            if (sorted)
            {
                sorted->prev = curr;
            }
            sorted = curr;
        }
        else
        {
            Node2* temp = sorted;
            while (temp->next && (ascending ? (temp->next->data < curr->data)
                                            : (temp->next->data > curr->data)))
            {
                temp = temp->next;
            }
            curr->prev = temp;
            curr->next = temp->next;
            if (temp->next)
            {
                temp->next->prev = curr;
            }
            temp->next = curr;
        }

        curr = next;
    }

    return sorted;
}

// Удаление стека
void destroyStack2(Node2*& top)
{
    while (top)
    {
        Node2* temp = top;
        top = top->next;
        delete temp;
    }
}

// ==========================================
// 4. ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ВВОДА
// ==========================================

int readInt(const string& prompt)
{
    int x;
    cout << prompt;
    cin >> x;

    while (cin.fail())
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Ошибка ввода! Повторите: ";
        cin >> x;
    }

    return x;
}

bool readSortOrder()
{
    int c;
    cout << "Сортировка: 1 - по возрастанию, 2 - по убыванию: ";
    cin >> c;

    while (cin.fail() || (c != 1 && c != 2))
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Введите 1 или 2: ";
        cin >> c;
    }

    return c == 1;
}

// ==========================================
// 5. ГЛАВНАЯ ФУНКЦИЯ
// ==========================================

int main()
{
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, ".UTF8");

    cout << "========================================================" << endl;
    cout << "   ЛАБОРАТОРНАЯ РАБОТА №11. СТЕКИ" << endl;
    cout << "========================================================" << endl;

    // ---------- СТЕК НА ОДНОНАПРАВЛЕННОМ СПИСКЕ ----------
    cout << "\n>>> РАБОТА СО СТЕКОМ НА ОДНОНАПРАВЛЕННОМ СПИСКЕ <<<" << endl;
    cout << "(вершина стека — первый элемент вывода)" << endl;

    Node1* top1 = nullptr;

    int n = readInt("Сколько элементов добавить в стек (push): ");
    for (int i = 0; i < n; i++)
    {
        int v = readInt("  Введите элемент #" + to_string(i + 1) + ": ");
        top1 = push1(top1, v);
    }
    cout << "Стек: ";
    printStack1(top1);

    cout << "\n--- Добавление в вершину (push) ---" << endl;
    int val = readInt("Введите значение: ");
    top1 = push1(top1, val);
    cout << "Результат: ";
    printStack1(top1);

    cout << "\n--- Добавление в основание (в конец) ---" << endl;
    val = readInt("Введите значение: ");
    top1 = addLast1(top1, val);
    cout << "Результат: ";
    printStack1(top1);

    cout << "\n--- Добавление по индексу ---" << endl;
    int idx = readInt("Введите индекс (0-based, 0 — вершина): ");
    val = readInt("Введите значение: ");
    top1 = addIndex1(top1, val, idx);
    cout << "Результат: ";
    printStack1(top1);

    cout << "\n--- Добавление ПЕРЕД заданным элементом ---" << endl;
    int target = readInt("Введите значение элемента, перед которым вставить: ");
    val = readInt("Введите новое значение: ");
    top1 = addBefore1(top1, target, val);
    cout << "Результат: ";
    printStack1(top1);

    cout << "\n--- Добавление ПОСЛЕ заданного элемента ---" << endl;
    target = readInt("Введите значение элемента, после которого вставить: ");
    val = readInt("Введите новое значение: ");
    top1 = addAfter1(top1, target, val);
    cout << "Результат: ";
    printStack1(top1);

    cout << "\n--- Удаление k элементов с индекса ---" << endl;
    idx = readInt("Введите индекс начала удаления: ");
    int k = readInt("Введите количество удаляемых элементов: ");
    top1 = removeKFromIndex1(top1, idx, k);
    cout << "Результат: ";
    printStack1(top1);

    cout << "\n--- Добавление k элементов с индекса ---" << endl;
    idx = readInt("Введите индекс, с которого вставлять: ");
    k = readInt("Введите количество вставляемых элементов: ");
    top1 = insertKFromIndex1(top1, idx, k);
    cout << "Результат: ";
    printStack1(top1);

    cout << "\n--- Сортировка вставками ---" << endl;
    bool asc1 = readSortOrder();
    top1 = sortStack1(top1, asc1);
    cout << "Отсортированный стек: ";
    printStack1(top1);

    cout << "\n--- pop (извлечение вершины) ---" << endl;
    int popped = 0;
    top1 = pop1(top1, popped);
    cout << "Извлечено: " << popped << endl;
    cout << "Стек после pop: ";
    printStack1(top1);

    destroyStack1(top1);
    cout << "Стек на однонаправленном списке удалён." << endl;

    // ---------- СТЕК НА ДВУНАПРАВЛЕННОМ СПИСКЕ ----------
    cout << "\n>>> РАБОТА СО СТЕКОМ НА ДВУНАПРАВЛЕННОМ СПИСКЕ <<<" << endl;
    cout << "(вершина стека — первый элемент вывода)" << endl;

    Node2* top2 = nullptr;

    n = readInt("Сколько элементов добавить в стек (push): ");
    for (int i = 0; i < n; i++)
    {
        int v = readInt("  Введите элемент #" + to_string(i + 1) + ": ");
        top2 = push2(top2, v);
    }
    cout << "Стек: ";
    printStack2(top2);

    cout << "\n--- Добавление в вершину (push) ---" << endl;
    val = readInt("Введите значение: ");
    top2 = push2(top2, val);
    cout << "Результат: ";
    printStack2(top2);

    cout << "\n--- Добавление в основание (в конец) ---" << endl;
    val = readInt("Введите значение: ");
    top2 = addLast2(top2, val);
    cout << "Результат: ";
    printStack2(top2);

    cout << "\n--- Добавление по индексу ---" << endl;
    idx = readInt("Введите индекс (0-based, 0 — вершина): ");
    val = readInt("Введите значение: ");
    top2 = addIndex2(top2, val, idx);
    cout << "Результат: ";
    printStack2(top2);

    cout << "\n--- Добавление ПЕРЕД заданным элементом ---" << endl;
    target = readInt("Введите значение элемента, перед которым вставить: ");
    val = readInt("Введите новое значение: ");
    top2 = addBefore2(top2, target, val);
    cout << "Результат: ";
    printStack2(top2);

    cout << "\n--- Добавление ПОСЛЕ заданного элемента ---" << endl;
    target = readInt("Введите значение элемента, после которого вставить: ");
    val = readInt("Введите новое значение: ");
    top2 = addAfter2(top2, target, val);
    cout << "Результат: ";
    printStack2(top2);

    cout << "\n--- Удаление k элементов с индекса ---" << endl;
    idx = readInt("Введите индекс начала удаления: ");
    k = readInt("Введите количество удаляемых элементов: ");
    top2 = removeKFromIndex2(top2, idx, k);
    cout << "Результат: ";
    printStack2(top2);

    cout << "\n--- Добавление k элементов с индекса ---" << endl;
    idx = readInt("Введите индекс, с которого вставлять: ");
    k = readInt("Введите количество вставляемых элементов: ");
    top2 = insertKFromIndex2(top2, idx, k);
    cout << "Результат: ";
    printStack2(top2);

    cout << "\n--- Сортировка вставками ---" << endl;
    bool asc2 = readSortOrder();
    top2 = sortStack2(top2, asc2);
    cout << "Отсортированный стек: ";
    printStack2(top2);

    cout << "\n--- pop (извлечение вершины) ---" << endl;
    top2 = pop2(top2, popped);
    cout << "Извлечено: " << popped << endl;
    cout << "Стек после pop: ";
    printStack2(top2);

    destroyStack2(top2);
    cout << "Стек на двунаправленном списке удалён." << endl;

    cout << "\n=== ПРОГРАММА ЗАВЕРШЕНА ===" << endl;
    return 0;
}