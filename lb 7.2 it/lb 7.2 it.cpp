Текст програми unit - тесту:
// UnitTest1.cpp -- Microsoft Native Unit Test Project (CppUnitTest)
// Лабораторна робота № 7.2, варіант 13 (ітераційний спосіб)
#include "pch.h"
#include "CppUnitTest.h"

#define UNIT_TEST
#include "../lb 7.2 it/lb 7.2 it.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest7_2_iter
{
    // допоміжна функція: створює динамічну матрицю з масиву значень (по рядках)
    static int** MakeMatrix(const int rows, const int cols, const int* values)
    {
        int** m = new int* [rows];
        for (int i = 0; i < rows; i++)
        {
            m[i] = new int[cols];
            for (int j = 0; j < cols; j++)
                m[i][j] = values[i * cols + j];
        }
        return m;
    }

    // допоміжна функція: знищує динамічну матрицю
    static void FreeMatrix(int** m, const int rows)
    {
        for (int i = 0; i < rows; i++)
            delete[] m[i];
        delete[] m;
    }

    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(MinInCol_ReturnsSmallestOfColumn)
        {
            int v[] = { 5, 9, 3, 2, 7, 1 };            // 3 x 2
            int** m = MakeMatrix(3, 2, v);
            Assert::AreEqual(3, MinInCol(m, 3, 0));    // стовпчик 0: 5, 3, 7
            Assert::AreEqual(1, MinInCol(m, 3, 1));    // стовпчик 1: 9, 2, 1
            FreeMatrix(m, 3);
        }

        TEST_METHOD(MaxOfEvenColMins_ThreeEvenColumns)
        {
            // мінімуми стовпчиків 0..4: 1, 0, 6, 0, 4 --> парні (0, 2, 4): 1, 6, 4 --> 6
            int v[] = { 1, 8, 6, 9, 4,
                        7, 0, 8, 0, 5,
                        2, 5, 9, 7, 8 };               // 3 x 5
            int** m = MakeMatrix(3, 5, v);
            Assert::AreEqual(6, MaxOfEvenColMins(m, 3, 5));
            FreeMatrix(m, 3);
        }

        TEST_METHOD(MaxOfEvenColMins_OddColumnsAreIgnored)
        {
            // непарні стовпчики (1, 3) мають великі мінімуми, але не враховуються
            int v[] = { 2, 100, 3, 100,
                        4, 100, 1, 100 };              // 2 x 4
            int** m = MakeMatrix(2, 4, v);
            Assert::AreEqual(2, MaxOfEvenColMins(m, 2, 4));   // min(стовпчик 0) = 2, min(стовпчик 2) = 1
            FreeMatrix(m, 2);
        }

        TEST_METHOD(MaxOfEvenColMins_SingleColumn)
        {
            int v[] = { 4, -7, 9 };                    // 3 x 1
            int** m = MakeMatrix(3, 1, v);
            Assert::AreEqual(-7, MaxOfEvenColMins(m, 3, 1));
            FreeMatrix(m, 3);
        }

        TEST_METHOD(MaxOfEvenColMins_NegativeNumbers)
        {
            int v[] = { -5, -1, -9,
                        -8, -2, -3 };                  // 2 x 3: мінімуми парних стовпчиків: -8, -9
            int** m = MakeMatrix(2, 3, v);
            Assert::AreEqual(-8, MaxOfEvenColMins(m, 2, 3));
            FreeMatrix(m, 2);
        }
    };
}

