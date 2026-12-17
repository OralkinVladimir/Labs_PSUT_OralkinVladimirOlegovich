#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

// ==========================================
// 1. СТРУКТУРЫ ДАННЫХ
// ==========================================

// Узел однонаправленного списка (основа очереди №1)
struct Node1
{
    int data;
    Node1* next;
};

// Узел двунаправленного списка (основа очереди №2)
struct Node2
{
    int data;
    Node2* prev;
    Node2* next;
};

// ==========================================
// ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ (Печать)
// ==========================================

// Печать очереди на однонаправленном списке (от головы к хвосту)
void printQueue1(Node1* head)
{
    if (!head)
    {
        cout << "[Очередь пуста]" << endl;
        return;
    }

    Node1* curr = head;
    while (curr)
    {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << endl;
}

// Печать очереди на двунаправленном списке (от головы к хвосту)
void printQueue2(Node2* head)
{
    if (!head)
    {
        cout << "[Очередь пуста]" << endl;
        return;
    }

    Node2* curr = head;
    while (curr)
    {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << endl;
}

// ==========================================
// 2. ОПЕРАЦИИ ДЛЯ ОЧЕРЕДИ НА ОДНОНАПРАВЛЕННОМ СПИСКЕ (Node1)
// ==========================================

// push_back — добавление в хвост (конец) очереди
Node1* pushBack1(Node1* head, int val)
{
    Node1* newNode = new Node1{val, nullptr};

    if (!head)
    {
        return newNode;
    }

    Node1* curr = head;
    while (curr->next)
    {
        curr = curr->next;
    }
    curr->next = newNode;
    return head;
}

// push_front — добавление в голову (начало) очереди
Node1* pushFront1(Node1* head, int val)
{
    return new Node1{val, head};
}

// pop_front — извлечение из головы очереди
Node1* popFront1(Node1* head, int& outVal)
{
    if (!head)
    {
        cout << "Очередь пуста!" << endl;
        return nullptr;
    }

    outVal = head->data;
    Node1* temp = head;
    head = head->next;
    delete temp;
    return head;
}

// Добавление по индексу (0-based, 0 — голова)
Node1* addIndex1(Node1* head, int val, int index)
{
    if (index < 0)
    {
        cout << "Некорректный индекс!" << endl;
        return head;
    }

    if (index == 0)
    {
        return pushFront1(head, val);
    }

    Node1* curr = head;
    for (int i = 0; i < index - 1 && curr; i++)
    {
        curr = curr->next;
    }

    if (!curr)
    {
        cout << "Индекс вне диапазона!" << endl;
        return head;
    }

    Node1* newNode = new Node1{val, curr->next};
    curr->next = newNode;
    return head;
}

// Добавление перед заданным элементом (по значению)
Node1* addBefore1(Node1* head, int target, int val)
{
    if (!head)
    {
        cout << "Очередь пуста!" << endl;
        return nullptr;
    }

    if (head->data == target)
    {
        return pushFront1(head, val);
    }

    Node1* curr = head;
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

    return head;
}

// Добавление после заданного элемента (по значению)
Node1* addAfter1(Node1* head, int target, int val)
{
    Node1* curr = head;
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

    return head;
}

// Удаление k элементов с заданного индекса
Node1* removeKFromIndex1(Node1* head, int index, int k)
{
    if (!head)
    {
        cout << "Очередь пуста!" << endl;
        return nullptr;
    }

    if (index < 0 || k < 0)
    {
        cout << "Некорректные параметры!" << endl;
        return head;
    }

    if (index == 0)
    {
        for (int i = 0; i < k && head; i++)
        {
            Node1* temp = head;
            head = head->next;
            delete temp;
        }
        return head;
    }

    Node1* curr = head;
    for (int i = 0; i < index - 1 && curr; i++)
    {
        curr = curr->next;
    }

    if (!curr)
    {
        cout << "Индекс вне диапазона!" << endl;
        return head;
    }

    for (int i = 0; i < k && curr->next; i++)
    {
        Node1* temp = curr->next;
        curr->next = temp->next;
        delete temp;
    }

    return head;
}

// Добавление k новых элементов, начиная с заданного индекса
Node1* insertKFromIndex1(Node1* head, int index, int k)
{
    if (index < 0 || k < 0)
    {
        cout << "Некорректные параметры!" << endl;
        return head;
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

        head = addIndex1(head, v, index + i);
    }

    return head;
}

// Сортировка вставками (ascending = true — по возрастанию)
Node1* sortQueue1(Node1* head, bool ascending = true)
{
    if (!head || !head->next)
    {
        return head;
    }

    Node1* sorted = nullptr;
    Node1* curr = head;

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

// Удаление очереди
void destroyQueue1(Node1*& head)
{
    while (head)
    {
        Node1* temp = head;
        head = head->next;
        delete temp;
    }
}

// ==========================================
// 3. ОПЕРАЦИИ ДЛЯ ОЧЕРЕДИ НА ДВУНАПРАВЛЕННОМ СПИСКЕ (Node2)
// ==========================================

// push_back — добавление в хвост (конец) очереди
Node2* pushBack2(Node2* head, int val)
{
    Node2* newNode = new Node2{val, nullptr, nullptr};

    if (!head)
    {
        return newNode;
    }

    Node2* curr = head;
    while (curr->next)
    {
        curr = curr->next;
    }
    curr->next = newNode;
    newNode->prev = curr;
    return head;
}

// push_front — добавление в голову (начало) очереди
Node2* pushFront2(Node2* head, int val)
{
    Node2* newNode = new Node2{val, nullptr, head};
    if (head)
    {
        head->prev = newNode;
    }
    return newNode;
}

// pop_front — извлечение из головы очереди
Node2* popFront2(Node2* head, int& outVal)
{
    if (!head)
    {
        cout << "Очередь пуста!" << endl;
        return nullptr;
    }

    outVal = head->data;
    Node2* temp = head;
    head = head->next;
    if (head)
    {
        head->prev = nullptr;
    }
    delete temp;
    return head;
}

// Добавление по индексу
Node2* addIndex2(Node2* head, int val, int index)
{
    if (index < 0)
    {
        cout << "Некорректный индекс!" << endl;
        return head;
    }

    if (index == 0)
    {
        return pushFront2(head, val);
    }

    Node2* curr = head;
    for (int i = 0; i < index - 1 && curr; i++)
    {
        curr = curr->next;
    }

    if (!curr)
    {
        cout << "Индекс вне диапазона!" << endl;
        return head;
    }

    Node2* newNode = new Node2{val, curr, curr->next};
    if (curr->next)
    {
        curr->next->prev = newNode;
    }
    curr->next = newNode;
    return head;
}

// Добавление перед заданным
Node2* addBefore2(Node2* head, int target, int val)
{
    Node2* curr = head;
    while (curr && curr->data != target)
    {
        curr = curr->next;
    }

    if (!curr)
    {
        cout << "Элемент " << target << " не найден!" << endl;
        return head;
    }

    if (curr == head)
    {
        return pushFront2(head, val);
    }

    Node2* newNode = new Node2{val, curr->prev, curr};
    curr->prev->next = newNode;
    curr->prev = newNode;
    return head;
}

// Добавление после заданного
Node2* addAfter2(Node2* head, int target, int val)
{
    Node2* curr = head;
    while (curr && curr->data != target)
    {
        curr = curr->next;
    }

    if (!curr)
    {
        cout << "Элемент " << target << " не найден!" << endl;
        return head;
    }

    Node2* newNode = new Node2{val, curr, curr->next};
    if (curr->next)
    {
        curr->next->prev = newNode;
    }
    curr->next = newNode;
    return head;
}

// Удаление k элементов с индекса
Node2* removeKFromIndex2(Node2* head, int index, int k)
{
    if (!head)
    {
        cout << "Очередь пуста!" << endl;
        return nullptr;
    }

    if (index < 0 || k < 0)
    {
        cout << "Некорректные параметры!" << endl;
        return head;
    }

    Node2* curr = head;
    for (int i = 0; i < index && curr; i++)
    {
        curr = curr->next;
    }

    if (!curr)
    {
        cout << "Индекс вне диапазона!" << endl;
        return head;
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
            head = curr->next;
        }

        if (curr->next)
        {
            curr->next->prev = curr->prev;
        }

        delete curr;
        curr = nextNode;
    }

    return head;
}

// Добавление k новых элементов, начиная с заданного индекса
Node2* insertKFromIndex2(Node2* head, int index, int k)
{
    if (index < 0 || k < 0)
    {
        cout << "Некорректные параметры!" << endl;
        return head;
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

        head = addIndex2(head, v, index + i);
    }

    return head;
}

// Сортировка вставками
Node2* sortQueue2(Node2* head, bool ascending = true)
{
    if (!head || !head->next)
    {
        return head;
    }

    Node2* sorted = nullptr;
    Node2* curr = head;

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

// Удаление очереди
void destroyQueue2(Node2*& head)
{
    while (head)
    {
        Node2* temp = head;
        head = head->next;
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
    cout << "   ЛАБОРАТОРНАЯ РАБОТА №11. ОЧЕРЕДИ" << endl;
    cout << "========================================================" << endl;

    // ---------- ОЧЕРЕДЬ НА ОДНОНАПРАВЛЕННОМ СПИСКЕ ----------
    cout << "\n>>> РАБОТА С ОЧЕРЕДЬЮ НА ОДНОНАПРАВЛЕННОМ СПИСКЕ <<<" << endl;
    cout << "(голова очереди — первый элемент вывода)" << endl;

    Node1* head1 = nullptr;

    int n = readInt("Сколько элементов добавить в очередь (push_back): ");
    for (int i = 0; i < n; i++)
    {
        int v = readInt("  Введите элемент #" + to_string(i + 1) + ": ");
        head1 = pushBack1(head1, v);
    }
    cout << "Очередь: ";
    printQueue1(head1);

    cout << "\n--- Добавление в голову (push_front) ---" << endl;
    int val = readInt("Введите значение: ");
    head1 = pushFront1(head1, val);
    cout << "Результат: ";
    printQueue1(head1);

    cout << "\n--- Добавление в хвост (push_back) ---" << endl;
    val = readInt("Введите значение: ");
    head1 = pushBack1(head1, val);
    cout << "Результат: ";
    printQueue1(head1);

    cout << "\n--- Добавление по индексу ---" << endl;
    int idx = readInt("Введите индекс (0-based, 0 — голова): ");
    val = readInt("Введите значение: ");
    head1 = addIndex1(head1, val, idx);
    cout << "Результат: ";
    printQueue1(head1);

    cout << "\n--- Добавление ПЕРЕД заданным элементом ---" << endl;
    int target = readInt("Введите значение элемента, перед которым вставить: ");
    val = readInt("Введите новое значение: ");
    head1 = addBefore1(head1, target, val);
    cout << "Результат: ";
    printQueue1(head1);

    cout << "\n--- Добавление ПОСЛЕ заданного элемента ---" << endl;
    target = readInt("Введите значение элемента, после которого вставить: ");
    val = readInt("Введите новое значение: ");
    head1 = addAfter1(head1, target, val);
    cout << "Результат: ";
    printQueue1(head1);

    cout << "\n--- Удаление k элементов с индекса ---" << endl;
    idx = readInt("Введите индекс начала удаления: ");
    int k = readInt("Введите количество удаляемых элементов: ");
    head1 = removeKFromIndex1(head1, idx, k);
    cout << "Результат: ";
    printQueue1(head1);

    cout << "\n--- Добавление k элементов с индекса ---" << endl;
    idx = readInt("Введите индекс, с которого вставлять: ");
    k = readInt("Введите количество вставляемых элементов: ");
    head1 = insertKFromIndex1(head1, idx, k);
    cout << "Результат: ";
    printQueue1(head1);

    cout << "\n--- Сортировка вставками ---" << endl;
    bool asc1 = readSortOrder();
    head1 = sortQueue1(head1, asc1);
    cout << "Отсортированная очередь: ";
    printQueue1(head1);

    cout << "\n--- pop_front (извлечение из головы) ---" << endl;
    int popped = 0;
    head1 = popFront1(head1, popped);
    cout << "Извлечено: " << popped << endl;
    cout << "Очередь после pop_front: ";
    printQueue1(head1);

    destroyQueue1(head1);
    cout << "Очередь на однонаправленном списке удалена." << endl;

    // ---------- ОЧЕРЕДЬ НА ДВУНАПРАВЛЕННОМ СПИСКЕ ----------
    cout << "\n>>> РАБОТА С ОЧЕРЕДЬЮ НА ДВУНАПРАВЛЕННОМ СПИСКЕ <<<" << endl;
    cout << "(голова очереди — первый элемент вывода)" << endl;

    Node2* head2 = nullptr;

    n = readInt("Сколько элементов добавить в очередь (push_back): ");
    for (int i = 0; i < n; i++)
    {
        int v = readInt("  Введите элемент #" + to_string(i + 1) + ": ");
        head2 = pushBack2(head2, v);
    }
    cout << "Очередь: ";
    printQueue2(head2);

    cout << "\n--- Добавление в голову (push_front) ---" << endl;
    val = readInt("Введите значение: ");
    head2 = pushFront2(head2, val);
    cout << "Результат: ";
    printQueue2(head2);

    cout << "\n--- Добавление в хвост (push_back) ---" << endl;
    val = readInt("Введите значение: ");
    head2 = pushBack2(head2, val);
    cout << "Результат: ";
    printQueue2(head2);

    cout << "\n--- Добавление по индексу ---" << endl;
    idx = readInt("Введите индекс (0-based, 0 — голова): ");
    val = readInt("Введите значение: ");
    head2 = addIndex2(head2, val, idx);
    cout << "Результат: ";
    printQueue2(head2);

    cout << "\n--- Добавление ПЕРЕД заданным элементом ---" << endl;
    target = readInt("Введите значение элемента, перед которым вставить: ");
    val = readInt("Введите новое значение: ");
    head2 = addBefore2(head2, target, val);
    cout << "Результат: ";
    printQueue2(head2);

    cout << "\n--- Добавление ПОСЛЕ заданного элемента ---" << endl;
    target = readInt("Введите значение элемента, после которого вставить: ");
    val = readInt("Введите новое значение: ");
    head2 = addAfter2(head2, target, val);
    cout << "Результат: ";
    printQueue2(head2);

    cout << "\n--- Удаление k элементов с индекса ---" << endl;
    idx = readInt("Введите индекс начала удаления: ");
    k = readInt("Введите количество удаляемых элементов: ");
    head2 = removeKFromIndex2(head2, idx, k);
    cout << "Результат: ";
    printQueue2(head2);

    cout << "\n--- Добавление k элементов с индекса ---" << endl;
    idx = readInt("Введите индекс, с которого вставлять: ");
    k = readInt("Введите количество вставляемых элементов: ");
    head2 = insertKFromIndex2(head2, idx, k);
    cout << "Результат: ";
    printQueue2(head2);

    cout << "\n--- Сортировка вставками ---" << endl;
    bool asc2 = readSortOrder();
    head2 = sortQueue2(head2, asc2);
    cout << "Отсортированная очередь: ";
    printQueue2(head2);

    cout << "\n--- pop_front (извлечение из головы) ---" << endl;
    head2 = popFront2(head2, popped);
    cout << "Извлечено: " << popped << endl;
    cout << "Очередь после pop_front: ";
    printQueue2(head2);

    destroyQueue2(head2);
    cout << "Очередь на двунаправленном списке удалена." << endl;

    cout << "\n=== ПРОГРАММА ЗАВЕРШЕНА ===" << endl;
    return 0;
}