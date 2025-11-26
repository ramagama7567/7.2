#include "pch.h"
#include "CppUnitTest.h"
#include "../7.2.cpp"
extern int FindMinInCol(int** a, int rowCount, int colIndex, int rowNo);
extern int SumMinsOfEvenCols(int** a, int rowCount, int colCount, int colNo);

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab72RecursionTests
{
    TEST_CLASS(Matrix72Tests)
    {
    public:
        int** CreateTestMatrix(int rows, int cols, int static_array[])
        {
            int** Q = new int* [rows];
            for (int i = 0; i < rows; i++) {
                Q[i] = new int[cols];
                for (int j = 0; j < cols; j++) {
                    Q[i][j] = static_array[i * cols + j];
                }
            }
            return Q;
        }

        void DeleteTestMatrix(int** Q, int rows)
        {
            for (int i = 0; i < rows; i++)
                delete[] Q[i];
            delete[] Q;
        }

        TEST_METHOD(Test_FindMinInCol)
        {
            const int R = 3, C = 4;
            int data[R * C] = { 10, 3, 7, 1, -5, 15, 0, 1, 20, -1, -10, 1 };
            int** A = CreateTestMatrix(R, C, data);

            Assert::AreEqual(-5, FindMinInCol(A, R, 0, 0), L"Test failed for FindMinInCol (Col 0)");

            Assert::AreEqual(-10, FindMinInCol(A, R, 2, 0), L"Test failed for FindMinInCol (Col 2)");

            DeleteTestMatrix(A, R);
        }

        TEST_METHOD(Test_SumMinsOfEvenCols)
        {
            const int R = 3, C = 4;
            int data[R * C] = { 10, 3, 7, 1, -5, 15, 0, 1, 20, -1, -10, 1 };
            int** A = CreateTestMatrix(R, C, data);

            const int expected_sum = -15;

            int actual_sum = SumMinsOfEvenCols(A, R, C, 0);

            Assert::AreEqual(expected_sum, actual_sum, L"Test failed for SumMinsOfEvenCols");

            DeleteTestMatrix(A, R);
        }
    };
}