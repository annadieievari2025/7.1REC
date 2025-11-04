// Lab_7_1_rec.cpp
// <Дєєва АННА>
// Лабораторна робота №7.1 (рекурсивний спосіб)
// Пошук заданих елементів та впорядкування рядків / стовпчиків матриці
// Варіант 8

#include <iostream>
#include <iomanip>
#include <ctime>
#include <Windows.h>
using namespace std;

void Create(int** R, const int rowCount, const int colCount, const int Low, const int High, int i = 0, int j = 0);
void Print(int** R, const int rowCount, const int colCount, int i = 0, int j = 0);
void Sort(int** R, const int rowCount, const int colCount, int j0 = 0, int j1 = 0);
void ChangeCols(int** R, const int col1, const int col2, const int rowCount, int i = 0);
void Calc(int** R, const int rowCount, const int colCount, int& S, int& k, int i = 0, int j = 0);

int main()
{
    SetConsoleOutputCP(1251);
    srand((unsigned)time(NULL));

    const int Low = -12;
    const int High = 37;
    const int rowCount = 7;
    const int colCount = 9;

    int** R = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        R[i] = new int[colCount];

    Create(R, rowCount, colCount, Low, High);
    cout << "Початкова матриця:" << endl;
    Print(R, rowCount, colCount);

    Sort(R, rowCount, colCount);
    cout << "Матриця після впорядкування стовпців:" << endl;
    Print(R, rowCount, colCount);

    int S = 0;
    int k = 0;
    Calc(R, rowCount, colCount, S, k);

    cout << "Сума елементів (S) = " << S << endl;
    cout << "Кількість елементів (k) = " << k << endl;

    cout << "Матриця після обнулення елементів за критерієм:" << endl;
    Print(R, rowCount, colCount);

    for (int i = 0; i < rowCount; i++)
        delete[] R[i];
    delete[] R;

    return 0;
}

void Create(int** R, const int rowCount, const int colCount, const int Low, const int High, int i, int j)
{
    if (i >= rowCount) return;
    R[i][j] = Low + rand() % (High - Low + 1);

    if (j < colCount - 1)
        Create(R, rowCount, colCount, Low, High, i, j + 1);
    else
        Create(R, rowCount, colCount, Low, High, i + 1, 0);
}

void Print(int** R, const int rowCount, const int colCount, int i, int j)
{
    if (i >= rowCount) { cout << endl; return; }

    cout << setw(5) << R[i][j];

    if (j < colCount - 1)
        Print(R, rowCount, colCount, i, j + 1);
    else
    {
        cout << endl;
        Print(R, rowCount, colCount, i + 1, 0);
    }
}

void Sort(int** R, const int rowCount, const int colCount, int j0, int j1)
{
    if (j0 >= colCount - 1) return;
    if (j1 >= colCount - j0 - 1)
    {
        Sort(R, rowCount, colCount, j0 + 1, 0);
        return;
    }

    if (
        (R[0][j1] > R[0][j1 + 1]) ||
        (R[0][j1] == R[0][j1 + 1] && R[1][j1] > R[1][j1 + 1]) ||
        (R[0][j1] == R[0][j1 + 1] && R[1][j1] == R[1][j1 + 1] && R[2][j1] > R[2][j1 + 1])
        )
        ChangeCols(R, j1, j1 + 1, rowCount);

    Sort(R, rowCount, colCount, j0, j1 + 1);
}

void ChangeCols(int** R, const int col1, const int col2, const int rowCount, int i)
{
    if (i >= rowCount) return;

    int tmp = R[i][col1];
    R[i][col1] = R[i][col2];
    R[i][col2] = tmp;

    ChangeCols(R, col1, col2, rowCount, i + 1);
}

void Calc(int** R, const int rowCount, const int colCount, int& S, int& k, int i, int j)
{
    if (i >= rowCount) return;

    if (R[i][j] > 0 || (R[i][j] % 3 != 0))
    {
        S += R[i][j];
        k++;
        R[i][j] = 0;
    }

    if (j < colCount - 1)
        Calc(R, rowCount, colCount, S, k, i, j + 1);
    else
        Calc(R, rowCount, colCount, S, k, i + 1, 0);
}
