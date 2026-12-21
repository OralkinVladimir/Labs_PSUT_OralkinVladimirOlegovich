#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

// ==========================================
// 1. СТРУКТУРЫ ДАННЫХ
// ==========================================

struct Node1 {
    int data;
    Node1* next;
};

struct Node2 {
    int data;
    Node2* prev;
    Node2* next;
};

// ==========================================
// ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ (Печать)
// ==========================================
void printList1(Node1* head) {
    if (!head) { cout << "[Пусто]" << endl; return; }
    Node1* curr = head;
    while (curr) {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << endl;
}

void printList2(Node2* head) {
    if (!head) { cout << "[Пусто]" << endl; return; }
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

Node1* addFirst1(Node1* head, int val) {
    return new Node1{val, head};
}

Node1* addLast1(Node1* head, int val) {
    Node1* newNode = new Node1{val, nullptr};
    if (!head) return newNode;
    Node1* curr = head;
    while (curr->next) curr = curr->next;
    curr->next = newNode;
    return head;
}

Node1* addIndex1(Node1* head, int val, int index) {
    if (index < 0) { cout << "Некорректный индекс!" << endl; return head; }
    if (index == 0) return addFirst1(head, val);
    Node1* curr = head;
    for (int i = 0; i < index - 1 && curr; i++) curr = curr->next;
    if (!curr) { cout << "Индекс вне диапазона!" << endl; return head; }
    Node1* newNode = new Node1{val, curr->next};
    curr->next = newNode;
    return head;
}

Node1* addBefore1(Node1* head, int target, int val) {
    if (!head) { cout << "Список пуст!" << endl; return nullptr; }
    if (head->data == target) return addFirst1(head, val);
    Node1* curr = head;
    while (curr->next && curr->next->data != target) curr = curr->next;
    if (curr->next) {
        Node1* newNode = new Node1{val, curr->next};
        curr->next = newNode;
    } else {
        cout << "Элемент " << target << " не найден!" << endl;
    }
    return head;
}

Node1* addAfter1(Node1* head, int target, int val) {
    Node1* curr = head;
    while (curr && curr->data != target) curr = curr->next;
    if (curr) {
        Node1* newNode = new Node1{val, curr->next};
        curr->next = newNode;
    } else {
        cout << "Элемент " << target << " не найден!" << endl;
    }
    return head;
}

Node1* removeKFromIndex1(Node1* head, int index, int k) {
    if (!head) { cout << "Список пуст!" << endl; return nullptr; }
    if (index < 0 || k < 0) { cout << "Некорректные параметры!" << endl; return head; }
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
    if (!curr) { cout << "Индекс вне диапазона!" << endl; return head; }
    for (int i = 0; i < k && curr->next; i++) {
        Node1* temp = curr->next;
        curr->next = temp->next;
        delete temp;
    }
    return head;
}

// ============================================================
// СОРТИРОВКА ВСТАВКАМИ (однонаправленный) — с трассировкой
// ============================================================
Node1* sortList1(Node1* head, bool ascending = true) {
    cout << "\n=== СОРТИРОВКА ВСТАВКАМИ (однонаправленный список) ===" << endl;
    cout << "Порядок: " << (ascending ? "по возрастанию" : "по убыванию") << endl;
    cout << "Исходный список: ";
    printList1(head);

    if (!head || !head->next) {
        cout << "Список слишком короткий — сортировка не требуется." << endl;
        cout << "Всего итераций: 0" << endl;
        return head;
    }

    Node1* sorted = nullptr;
    Node1* curr = head;

    int outerIter = 0;   // количество внешних итераций (взятие узла)
    int innerIter = 0;   // количество внутренних итераций (проход по отсортированной части)
    int compareCount = 0; // количество сравнений

    while (curr) {
        outerIter++;
        Node1* next = curr->next;

        cout << "\n--- Внешняя итерация #" << outerIter << " ---" << endl;
        cout << "  Берём узел со значением: " << curr->data << endl;
        cout << "  Отсортированная часть до вставки: ";
        printList1(sorted);

        bool placeBefore = (!sorted) ||
            (ascending ? (sorted->data >= curr->data)
                       : (sorted->data <= curr->data));

        if (placeBefore) {
            compareCount++;
            cout << "  Сравнение: " << curr->data << " " 
                 << (ascending ? ">=" : "<=") << " " 
                 << (sorted ? to_string(sorted->data) : "пусто")
                 << " -> вставляем в НАЧАЛО" << endl;
            curr->next = sorted;
            sorted = curr;
        } else {
            Node1* temp = sorted;
            int localInner = 0;

            cout << "  Ищем место для вставки " << curr->data << ":" << endl;
            while (temp->next &&
                   (ascending ? (temp->next->data < curr->data)
                              : (temp->next->data > curr->data))) {
                innerIter++;
                localInner++;
                compareCount++;
                cout << "    Внутренняя итерация #" << innerIter
                     << ": сравниваем " << temp->next->data
                     << " " << (ascending ? "<" : ">") << " " << curr->data
                     << " -> продолжаем движение" << endl;
                temp = temp->next;
            }
            // последнее сравнение (если есть с чем сравнивать)
            if (temp->next) {
                compareCount++;
                cout << "    Сравнение: " << temp->next->data
                     << " " << (ascending ? ">=" : "<=") << " " << curr->data
                     << " -> место найдено после " << temp->data << endl;
            } else {
                cout << "    Достигнут конец отсортированной части -> вставляем после "
                     << temp->data << endl;
            }

            curr->next = temp->next;
            temp->next = curr;
        }

        cout << "  Отсортированная часть после вставки: ";
        printList1(sorted);

        curr = next;
    }

    cout << "\n=== ИТОГИ СОРТИРОВКИ (однонаправленный) ===" << endl;
    cout << "Внешних итераций (взятие узлов): " << outerIter << endl;
    cout << "Внутренних итераций (проходов по отсортированной части): " << innerIter << endl;
    cout << "Всего сравнений: " << compareCount << endl;
    cout << "Отсортированный список: ";
    printList1(sorted);

    return sorted;
}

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

Node2* addFirst2(Node2* head, int val) {
    Node2* newNode = new Node2{val, nullptr, head};
    if (head) head->prev = newNode;
    return newNode;
}

Node2* addLast2(Node2* head, int val) {
    Node2* newNode = new Node2{val, nullptr, nullptr};
    if (!head) return newNode;
    Node2* curr = head;
    while (curr->next) curr = curr->next;
    curr->next = newNode;
    newNode->prev = curr;
    return head;
}

Node2* addIndex2(Node2* head, int val, int index) {
    if (index < 0) { cout << "Некорректный индекс!" << endl; return head; }
    if (index == 0) return addFirst2(head, val);
    Node2* curr = head;
    for (int i = 0; i < index - 1 && curr; i++) curr = curr->next;
    if (!curr) { cout << "Индекс вне диапазона!" << endl; return head; }
    Node2* newNode = new Node2{val, curr, curr->next};
    if (curr->next) curr->next->prev = newNode;
    curr->next = newNode;
    return head;
}

Node2* addBefore2(Node2* head, int target, int val) {
    Node2* curr = head;
    while (curr && curr->data != target) curr = curr->next;
    if (!curr) { cout << "Элемент " << target << " не найден!" << endl; return head; }
    if (curr == head) return addFirst2(head, val);
    Node2* newNode = new Node2{val, curr->prev, curr};
    curr->prev->next = newNode;
    curr->prev = newNode;
    return head;
}

Node2* addAfter2(Node2* head, int target, int val) {
    Node2* curr = head;
    while (curr && curr->data != target) curr = curr->next;
    if (!curr) { cout << "Элемент " << target << " не найден!" << endl; return head; }
    Node2* newNode = new Node2{val, curr, curr->next};
    if (curr->next) curr->next->prev = newNode;
    curr->next = newNode;
    return head;
}

Node2* removeKFromIndex2(Node2* head, int index, int k) {
    if (!head) { cout << "Список пуст!" << endl; return nullptr; }
    if (index < 0 || k < 0) { cout << "Некорректные параметры!" << endl; return head; }
    Node2* curr = head;
    for (int i = 0; i < index && curr; i++) curr = curr->next;
    if (!curr) { cout << "Индекс вне диапазона!" << endl; return head; }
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

// ============================================================
// СОРТИРОВКА ВСТАВКАМИ (двунаправленный) — с трассировкой
// ============================================================
Node2* sortList2(Node2* head, bool ascending = true) {
    cout << "\n=== СОРТИРОВКА ВСТАВКАМИ (двунаправленный список) ===" << endl;
    cout << "Порядок: " << (ascending ? "по возрастанию" : "по убыванию") << endl;
    cout << "Исходный список: ";
    printList2(head);

    if (!head || !head->next) {
        cout << "Список слишком короткий — сортировка не требуется." << endl;
        cout << "Всего итераций: 0" << endl;
        return head;
    }

    Node2* sorted = nullptr;
    Node2* curr = head;

    int outerIter = 0;
    int innerIter = 0;
    int compareCount = 0;

    while (curr) {
        outerIter++;
        Node2* next = curr->next;

        cout << "\n--- Внешняя итерация #" << outerIter << " ---" << endl;
        cout << "  Берём узел со значением: " << curr->data << endl;
        cout << "  Отсортированная часть до вставки: ";
        printList2(sorted);

        bool placeBefore = (!sorted) ||
            (ascending ? (sorted->data >= curr->data)
                       : (sorted->data <= curr->data));

        if (placeBefore) {
            compareCount++;
            cout << "  Сравнение: " << curr->data << " "
                 << (ascending ? ">=" : "<=") << " "
                 << (sorted ? to_string(sorted->data) : "пусто")
                 << " -> вставляем в НАЧАЛО" << endl;
            curr->prev = nullptr;
            curr->next = sorted;
            if (sorted) sorted->prev = curr;
            sorted = curr;
        } else {
            Node2* temp = sorted;

            cout << "  Ищем место для вставки " << curr->data << ":" << endl;
            while (temp->next &&
                   (ascending ? (temp->next->data < curr->data)
                              : (temp->next->data > curr->data))) {
                innerIter++;
                compareCount++;
                cout << "    Внутренняя итерация #" << innerIter
                     << ": сравниваем " << temp->next->data
                     << " " << (ascending ? "<" : ">") << " " << curr->data
                     << " -> продолжаем движение" << endl;
                temp = temp->next;
            }
            if (temp->next) {
                compareCount++;
                cout << "    Сравнение: " << temp->next->data
                     << " " << (ascending ? ">=" : "<=") << " " << curr->data
                     << " -> место найдено после " << temp->data << endl;
            } else {
                cout << "    Достигнут конец отсортированной части -> вставляем после "
                     << temp->data << endl;
            }

            curr->prev = temp;
            curr->next = temp->next;
            if (temp->next) temp->next->prev = curr;
            temp->next = curr;
        }

        cout << "  Отсортированная часть после вставки: ";
        printList2(sorted);

        curr = next;
    }

    cout << "\n=== ИТОГИ СОРТИРОВКИ (двунаправленный) ===" << endl;
    cout << "Внешних итераций (взятие узлов): " << outerIter << endl;
    cout << "Внутренних итераций (проходов по отсортированной части): " << innerIter << endl;
    cout << "Всего сравнений: " << compareCount << endl;
    cout << "Отсортированный список: ";
    printList2(sorted);

    return sorted;
}

void destroyList2(Node2*& head) {
    while (head) {
        Node2* temp = head;
        head = head->next;
        delete temp;
    }
}

// ==========================================
// 4. ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ВВОДА
// ==========================================
int readInt(const string& prompt) {
    int x;
    cout << prompt;
    cin >> x;
    while (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Ошибка ввода! Повторите: ";
        cin >> x;
    }
    return x;
}

bool readSortOrder() {
    int c;
    cout << "Сортировка: 1 - по возрастанию, 2 - по убыванию: ";
    cin >> c;
    while (cin.fail() || (c != 1 && c != 2)) {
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
int main() {
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, ".UTF8");

    cout << "========================================================" << endl;
    cout << "   ЛАБОРАТОРНАЯ РАБОТА №11. СПИСКИ" << endl;
    cout << "========================================================" << endl;

    // ---------- ОДНОНАПРАВЛЕННЫЙ СПИСОК ----------
    cout << "\n>>> РАБОТА С ОДНОНАПРАВЛЕННЫМ СПИСКОМ <<<" << endl;

    Node1* head1 = nullptr;

    int n = readInt("Сколько элементов добавить в конец списка: ");
    for (int i = 0; i < n; i++) {
        int v = readInt("  Введите элемент #" + to_string(i + 1) + ": ");
        head1 = addLast1(head1, v);
    }
    cout << "Список: "; printList1(head1);

    cout << "\n--- Добавление в начало ---" << endl;
    int val = readInt("Введите значение: ");
    head1 = addFirst1(head1, val);
    cout << "Результат: "; printList1(head1);

    cout << "\n--- Добавление в конец ---" << endl;
    val = readInt("Введите значение: ");
    head1 = addLast1(head1, val);
    cout << "Результат: "; printList1(head1);

    cout << "\n--- Добавление по индексу ---" << endl;
    int idx = readInt("Введите индекс (0-based): ");
    val = readInt("Введите значение: ");
    head1 = addIndex1(head1, val, idx);
    cout << "Результат: "; printList1(head1);

    cout << "\n--- Добавление ПЕРЕД заданным элементом ---" << endl;
    int target = readInt("Введите значение элемента, перед которым вставить: ");
    val = readInt("Введите новое значение: ");
    head1 = addBefore1(head1, target, val);
    cout << "Результат: "; printList1(head1);

    cout << "\n--- Добавление ПОСЛЕ заданного элемента ---" << endl;
    target = readInt("Введите значение элемента, после которого вставить: ");
    val = readInt("Введите новое значение: ");
    head1 = addAfter1(head1, target, val);
    cout << "Результат: "; printList1(head1);

    cout << "\n--- Удаление k элементов с индекса ---" << endl;
    idx = readInt("Введите индекс начала удаления: ");
    int k = readInt("Введите количество удаляемых элементов: ");
    head1 = removeKFromIndex1(head1, idx, k);
    cout << "Результат: "; printList1(head1);

    cout << "\n--- Сортировка вставками ---" << endl;
    bool asc1 = readSortOrder();
    head1 = sortList1(head1, asc1);
    cout << "Отсортированный список: "; printList1(head1);

    destroyList1(head1);
    cout << "Однонаправленный список удалён." << endl;


    // ---------- ДВУНАПРАВЛЕННЫЙ СПИСОК ----------
    cout << "\n>>> РАБОТА С ДВУНАПРАВЛЕННЫМ СПИСКОМ <<<" << endl;

    Node2* head2 = nullptr;

    n = readInt("Сколько элементов добавить в конец списка: ");
    for (int i = 0; i < n; i++) {
        int v = readInt("  Введите элемент #" + to_string(i + 1) + ": ");
        head2 = addLast2(head2, v);
    }
    cout << "Список: "; printList2(head2);

    cout << "\n--- Добавление в начало ---" << endl;
    val = readInt("Введите значение: ");
    head2 = addFirst2(head2, val);
    cout << "Результат: "; printList2(head2);

    cout << "\n--- Добавление в конец ---" << endl;
    val = readInt("Введите значение: ");
    head2 = addLast2(head2, val);
    cout << "Результат: "; printList2(head2);

    cout << "\n--- Добавление по индексу ---" << endl;
    idx = readInt("Введите индекс (0-based): ");
    val = readInt("Введите значение: ");
    head2 = addIndex2(head2, val, idx);
    cout << "Результат: "; printList2(head2);

    cout << "\n--- Добавление ПЕРЕД заданным элементом ---" << endl;
    target = readInt("Введите значение элемента, перед которым вставить: ");
    val = readInt("Введите новое значение: ");
    head2 = addBefore2(head2, target, val);
    cout << "Результат: "; printList2(head2);

    cout << "\n--- Добавление ПОСЛЕ заданного элемента ---" << endl;
    target = readInt("Введите значение элемента, после которого вставить: ");
    val = readInt("Введите новое значение: ");
    head2 = addAfter2(head2, target, val);
    cout << "Результат: "; printList2(head2);

    cout << "\n--- Удаление k элементов с индекса ---" << endl;
    idx = readInt("Введите индекс начала удаления: ");
    k = readInt("Введите количество удаляемых элементов: ");
    head2 = removeKFromIndex2(head2, idx, k);
    cout << "Результат: "; printList2(head2);

    cout << "\n--- Сортировка вставками ---" << endl;
    bool asc2 = readSortOrder();
    head2 = sortList2(head2, asc2);
    cout << "Отсортированный список: "; printList2(head2);

    destroyList2(head2);
    cout << "Двунаправленный список удалён." << endl;

    cout << "\n=== ПРОГРАММА ЗАВЕРШЕНА ===" << endl;
    return 0;
}