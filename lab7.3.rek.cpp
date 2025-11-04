// Lab7.3.rek.cpp
// <Пелещишин Катерина>
// Лабораторна робота № 7.3.rek
// Опрацювання динамічних багатовимірних масивів. Рекурсивний спосіб.
// Варіант 19
#include <iostream>
#include <iomanip>
#include <time.h>
#include <climits>
using namespace std;

// функції для створення/введення/виведення матриці рекурсивно
void CreateRow(int** a, const int rowNo, const int n, const int Low, const int High, int colNo);
void CreateRows(int** a, const int n, const int Low, const int High, int rowNo);
void InputRow(int** a, const int rowNo, const int n, int colNo);
void InputRows(int** a, const int n, int rowNo);
void PrintRow(int** a, const int rowNo, const int n, int colNo);
void PrintRows(int** a, const int n, int rowNo);

// Функції для задачі 1 (сума по рядках без від’ємних)
// обчислює суму і перевіряє на наявність від’ємних у рядку (вихідні параметри)
void SumRowRecursive(int** a, const int n, const int rowNo, int colNo, int& rowSum, bool& hasNegative);
// обходить рядки рекурсивно і повертає загальну суму рядків, які не містять від’ємних
int SumRowsWithoutNegativesRecursive(int** a, const int n, int rowNo);

// Функції для задачі 2 (мінімум серед сум діагоналей паралельних головній)
// обчислює суму k-тої діагоналі над головною (елементи a[i][i+k])
int SumDiagAbove(int** a, const int n, int k, int i);
// обчислює суму k-тої діагоналі під головною (елементи a[i+k][i])
int SumDiagBelow(int** a, const int n, int k, int i);
// рекурсивно обчислює мінімум серед сум діагоналей (k від 1 до n-1) і повертає його
int MinSumParDiagRecursive(int** a, const int n, int k, int currentMin);
// обгортка — виводить результат (void-функція відповідно до умови)
void MinSumOfParDiag(int** a, const int n);

int main()
{
    srand((unsigned)time(NULL));
    int n;
    cout << "Enter matrix size n: ";
    cin >> n;

    int Low = -9, High = 9;

    // створення динамічної квадратної матриці
    int** a = new int* [n];
    for (int i = 0; i < n; ++i)
        a[i] = new int[n];

    // вибір способу заповнення
    cout << "Choose input mode: (1) manual, (2) random: ";
    int choice;
    cin >> choice;
    if (choice == 1)
        InputRows(a, n, 0);
    else
        CreateRows(a, n, Low, High, 0);

    PrintRows(a, n, 0);

    // 1) сума елементів у рядках без від'ємних
    int sum = SumRowsWithoutNegativesRecursive(a, n, 0);
    cout << "Sum of elements in rows without negative numbers = " << sum << endl;

    // 2) мінімум серед сум діагоналей, паралельних головній
    MinSumOfParDiag(a, n);

    // звільнення пам'яті
    for (int i = 0; i < n; ++i)
        delete[] a[i];
    delete[] a;

    return 0;
}

// реалізації допоміжних рекурсивних процедур

// створення одного рядка випадковими числами
void CreateRow(int** a, const int rowNo, const int n, const int Low, const int High, int colNo)
{
    a[rowNo][colNo] = Low + rand() % (High - Low + 1);
    if (colNo < n - 1) CreateRow(a, rowNo, n, Low, High, colNo + 1);
}

// створення усіх рядків
void CreateRows(int** a, const int n, const int Low, const int High, int rowNo)
{
    CreateRow(a, rowNo, n, Low, High, 0);
    if (rowNo < n - 1) CreateRows(a, n, Low, High, rowNo + 1);
}

// введення одного рядка з клавіатури
void InputRow(int** a, const int rowNo, const int n, int colNo)
{
    cout << "a[" << rowNo << "][" << colNo << "] = ";
    cin >> a[rowNo][colNo];
    if (colNo < n - 1) InputRow(a, rowNo, n, colNo + 1);
}

// введення усіх рядків
void InputRows(int** a, const int n, int rowNo)
{
    InputRow(a, rowNo, n, 0);
    if (rowNo < n - 1) InputRows(a, n, rowNo + 1);
}

// друк одного рядка
void PrintRow(int** a, const int rowNo, const int n, int colNo)
{
    cout << setw(5) << a[rowNo][colNo];
    if (colNo < n - 1) PrintRow(a, rowNo, n, colNo + 1);
    else cout << endl;
}

// друк усієї матриці
void PrintRows(int** a, const int n, int rowNo)
{
    PrintRow(a, rowNo, n, 0);
    if (rowNo < n - 1) PrintRows(a, n, rowNo + 1);
    else cout << endl;
}

// Задача 1: сумування рядків без від'ємних (рекурсія)

// обчислення суми елементів рядка і перевірка на наявність від'ємних
// rowSum і hasNegative — вихідні параметри
void SumRowRecursive(int** a, const int n, const int rowNo, int colNo, int& rowSum, bool& hasNegative)
{
    // додати поточний елемент у суму і перевірити знак
    rowSum += a[rowNo][colNo];
    if (a[rowNo][colNo] < 0) hasNegative = true;

    if (colNo < n - 1)
        SumRowRecursive(a, n, rowNo, colNo + 1, rowSum, hasNegative);
    // інакше — кінець рядка, значення повернуться через посилання
}

// рекурсивно пройти всі рядки і накопичити суму лише тих, що без від'ємних
int SumRowsWithoutNegativesRecursive(int** a, const int n, int rowNo)
{
    if (rowNo >= n) return 0; // база: більше рядків немає

    int rowSum = 0;
    bool hasNegative = false;
    SumRowRecursive(a, n, rowNo, 0, rowSum, hasNegative);

    int add = (!hasNegative) ? rowSum : 0;
    return add + SumRowsWithoutNegativesRecursive(a, n, rowNo + 1);
}

// Задача 2: мінімум серед сум діагоналей (рекурсія)
// 
// сума діагоналі над головною з початковим індексом i (елементи a[i][i+k])
int SumDiagAbove(int** a, const int n, int k, int i)
{
    if (i >= n - k) return 0;
    return a[i][i + k] + SumDiagAbove(a, n, k, i + 1);
}

// сума діагоналі під головною з початковим індексом i (елементи a[i+k][i])
int SumDiagBelow(int** a, const int n, int k, int i)
{
    if (i >= n - k) return 0;
    return a[i + k][i] + SumDiagBelow(a, n, k, i + 1);
}

// рекурсивно перебір k (1..n-1), оновлення currentMin
int MinSumParDiagRecursive(int** a, const int n, int k, int currentMin)
{
    if (k >= n) return currentMin; // завершення перебору

    int sumAbove = SumDiagAbove(a, n, k, 0);
    if (sumAbove < currentMin) currentMin = sumAbove;

    int sumBelow = SumDiagBelow(a, n, k, 0);
    if (sumBelow < currentMin) currentMin = sumBelow;

    return MinSumParDiagRecursive(a, n, k + 1, currentMin);
}

// обгортка — виводить результат (void)
void MinSumOfParDiag(int** a, const int n)
{
    int minSum = MinSumParDiagRecursive(a, n, 1, INT_MAX);
    if (minSum == INT_MAX)
        cout << "No parallel diagonals found." << endl;
    else
        cout << "Minimum among sums of diagonals parallel to the main diagonal = " << minSum << endl;
}