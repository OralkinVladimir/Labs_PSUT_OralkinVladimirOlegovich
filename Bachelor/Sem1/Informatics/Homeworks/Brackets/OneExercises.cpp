#include <iostream>
#include <clocale>
using namespace std;

// Структура узла связного списка (стека)
struct Node {
    char data;
    Node* head;   // указатель на вершину стека
    Node* next;   // указатель на следующий узел
};

// Добавление элемента в стек
void Push(char data, Node* MyNode) {
    Node* newNode = new Node;
    newNode->data = data;
    newNode->next = MyNode->head;
    MyNode->head = newNode;
}

// Удаление элемента с вершины стека
void Pop(Node* MyNode) {
    if (MyNode->head != NULL) {
        Node* temp = MyNode->head;
        MyNode->head = MyNode->head->next;
        delete temp;
    }
}

// Очистка стека и освобождение памяти
void ClearStack(Node* MyNode) {
    while (MyNode->head != NULL) {
        Pop(MyNode);
    }
}

int main() {
    setlocale(LC_ALL, ".UTF8");

    // Создаётся объект стека
    Node* MyNode = new Node;
    // Указатель head устанавливается в NULL, то есть стек пока пустой
    MyNode->head = NULL;

    char data;
    int n;
    bool f = false;      // были ли открывающие скобки
    bool error = false;  // флаг ошибки (добавлен для корректности)

    // α — начало основного блока
    cout << "Сколько символов хотели бы ввести: ";
    cin >> n;

    cout << "Вводите символы: ";

    // Цикл по символам
    for (int i = 1; i <= n; i++) {
        cin >> data;

        // Если символ — открывающая скобка, добавляем в стек
        if (data == '[' || data == '(' || data == '{') {
            Push(data, MyNode);
            f = true;
        }
        // Если символ — закрывающая скобка
        else if (data == ']' || data == ')' || data == '}') {
            // Проверяем, не пуст ли стек
            if (MyNode->head != NULL) {
                // Проверяем соответствие закрывающей скобки вершине стека
                if ((data == ']' && MyNode->head->data == '[') ||
                    (data == '}' && MyNode->head->data == '{') ||
                    (data == ')' && MyNode->head->data == '(')) {
                    Pop(MyNode);
                }
                else {
                    // Несоответствие типа скобок — фиксируем ошибку
                    error = true;
                }
            }
            else {
                // Закрывающая скобка при пустом стеке — ошибка
                error = true;
            }
        }
    }

    // δ — финальная проверка
    // Стек должен быть пуст, были открывающие скобки и не возникло ошибок
    if (MyNode->head == NULL && f == true && error == false) {
        cout << "\nВсе скобки расположены верно!\n";
    } else {
        cout << "\nОшибка\n";
    }

    // Очищается стек и освобождается память, чтобы избежать утечек
    ClearStack(MyNode);
    delete MyNode;

    return 0;
} // ( { [ ] ) } ) или ((слон){сбежал})