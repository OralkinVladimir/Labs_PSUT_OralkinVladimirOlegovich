#include <clocale>
#include <iostream>
using namespace std;

int sol = 0;           // счётчик решений
int pos[8];            // pos[строка] = столбец

void place(int row, int cols, int d1, int d2)
{
    if (row == 8)
    {
        sol++;
        cout << "Решение #" << sol << ": ";
        for (int i = 0; i < 8; i++) cout << "(" << i + 1 << "," << pos[i] + 1 << ") ";
        cout << "\n";
        return;
    }
    for (int c = 0; c < 8; c++)
    {
        int a = row - c + 7, b = row + c;
        if (cols & (1 << c) || d1 & (1 << a) || d2 & (1 << b)) continue;
        pos[row] = c;
        place(row + 1, cols | (1 << c), d1 | (1 << a), d2 | (1 << b));
    }
}

int main()
{
    setlocale(LC_ALL, ".UTF8");
    place(0, 0, 0, 0);
    cout << "\nВсего решений: " << sol << "\n";
    return 0;
}