#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab7.3.rek.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(Test_SumRowsWithoutNegativesRecursive)
		{
			const int n = 3;
			int** a = new int* [n];
			for (int i = 0; i < n; ++i)
				a[i] = new int[n];

			// Матриця для тесту:
			//  1   2   3
			// -1   4   5
			//  0   7   8
			a[0][0] = 1;  a[0][1] = 2;  a[0][2] = 3;
			a[1][0] = -1; a[1][1] = 4;  a[1][2] = 5;
			a[2][0] = 0;  a[2][1] = 7;  a[2][2] = 8;

			// рядки без від’ємних: 1-й і 3-й → (1+2+3) + (0+7+8) = 21
			int result = SumRowsWithoutNegativesRecursive(a, n, 0);
			Assert::AreEqual(21, result);

			for (int i = 0; i < n; ++i)
				delete[] a[i];
			delete[] a;
		}

		TEST_METHOD(Test_MinSumParDiagRecursive)
		{
			const int n = 3;
			int** a = new int* [n];
			for (int i = 0; i < n; ++i)
				a[i] = new int[n];

			// Матриця:
			//  1   2   3
			//  4   5   6
			//  7   8   9
			a[0][0] = 1; a[0][1] = 2; a[0][2] = 3;
			a[1][0] = 4; a[1][1] = 5; a[1][2] = 6;
			a[2][0] = 7; a[2][1] = 8; a[2][2] = 9;

			// Діагоналі паралельні головній:
			// над: {2,6} = 8; {3} = 3
			// під: {4,8} = 12; {7} = 7
			// мінімум = 3
			int minSum = MinSumParDiagRecursive(a, n, 1, INT_MAX);
			Assert::AreEqual(3, minSum);

			for (int i = 0; i < n; ++i)
				delete[] a[i];
			delete[] a;
		}
	};
}