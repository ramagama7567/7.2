#include <iostream>
#include <iomanip>
#include <time.h>  
#include <climits>

using namespace std;

void CreateRow(int** a, int rowNo, int colCount, int Low, int High, int colNo)
{
    a[rowNo][colNo] = Low + rand() % (High - Low + 1);
    if (colNo < colCount - 1)
        CreateRow(a, rowNo, colCount, Low, High, colNo + 1);
}

void CreateRows(int** a, int rowCount, int colCount, int Low, int High, int rowNo)
{
    CreateRow(a, rowNo, colCount, Low, High, 0);
    if (rowNo < rowCount - 1)
        CreateRows(a, rowCount, colCount, Low, High, rowNo + 1);
}

void PrintRow(int** a, int rowNo, int colCount, int colNo)
{
    cout << setw(5) << a[rowNo][colNo];
    if (colNo < colCount - 1)
        PrintRow(a, rowNo, colCount, colNo + 1);
    else
        cout << endl;
}

void PrintRows(int** a, int rowCount, int colCount, int rowNo)
{
    PrintRow(a, rowNo, colCount, 0);
    if (rowNo < rowCount - 1)
        PrintRows(a, rowCount, colCount, rowNo + 1);
    else
        cout << endl;
}

int FindMinInCol(int** a, int rowCount, int colIndex, int rowNo)
{
    if (rowNo == rowCount - 1)
    {
        return a[rowNo][colIndex];
    }

    int minOfRest = FindMinInCol(a, rowCount, colIndex, rowNo + 1);

    if (a[rowNo][colIndex] < minOfRest)
    {
        return a[rowNo][colIndex];
    }
    else
    {
        return minOfRest;
    }
}


int SumMinsOfEvenCols(int** a, int rowCount, int colCount, int colNo)
{
    if (colNo >= colCount)
    {
        return 0; 
    }

    int minCol = FindMinInCol(a, rowCount, colNo, 0);

    int sumOfRest = SumMinsOfEvenCols(a, rowCount, colCount, colNo + 2);

    return minCol + sumOfRest;
}

int main()
{
    srand((unsigned)time(NULL));

    int rowCount, colCount;
    cout << "Enter (k): ";
    cin >> rowCount;
    cout << "Enter (n): ";
    cin >> colCount;

    int Low = -50;
    int High = 50;

    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    CreateRows(a, rowCount, colCount, Low, High, 0);

    cout << "start (" << rowCount << "x" << colCount << "):" << endl;
    PrintRows(a, rowCount, colCount, 0);

    int totalSum = SumMinsOfEvenCols(a, rowCount, colCount, 0);

    cout << "Sum: " << totalSum << endl;

    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}