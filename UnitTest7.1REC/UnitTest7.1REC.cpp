#include "pch.h"
#include "CppUnitTest.h"
#include "../7.1REC/7.1REC.cpp"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestCreate)
		{
			const int rows = 3, cols = 3;
			int** R = new int* [rows];
			for (int i = 0; i < rows; i++)
				R[i] = new int[cols];

			Create(R, rows, cols, -5, 5);

			bool inRange = true;
			for (int i = 0; i < rows; i++)
				for (int j = 0; j < cols; j++)
					if (R[i][j] < -5 || R[i][j] > 5)
						inRange = false;

			Assert::IsTrue(inRange);

			for (int i = 0; i < rows; i++)
				delete[] R[i];
			delete[] R;
		}

		TEST_METHOD(TestSort)
		{
			const int rows = 3, cols = 3;
			int** R = new int* [rows];
			for (int i = 0; i < rows; i++)
				R[i] = new int[cols];

			int data[3][3] = {
				{ 9, 3, 5 },
				{ 4, 1, 2 },
				{ 7, 6, 0 }
			};
			for (int i = 0; i < rows; i++)
				for (int j = 0; j < cols; j++)
					R[i][j] = data[i][j];

			Sort(R, rows, cols);

			Assert::IsTrue(R[0][0] <= R[0][1]);
			Assert::IsTrue(R[0][1] <= R[0][2]);

			for (int i = 0; i < rows; i++)
				delete[] R[i];
			delete[] R;
		}
	};
}
