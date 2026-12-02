#include "pch.h"
#include "CppUnitTest.h"
#include "../lab11.1c/lab11.1c.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest11_1c
{
	TEST_CLASS(UnitTest11_1c)
	{
	public:

		TEST_METHOD(TestMethod1)
		{
			// тестовий файл: крапки у позиціях
			// (1,6) (1,27) (3,11) (3,12) (3,13) (4,10) (4,15)
			// четверта від кінця крапка – (3,12)
			const char* fname = "test11_1c.txt";
			FILE* f = fopen(fname, "w");
			fprintf(f, "Hello. This is a test file.\n");
			fprintf(f, "Second line, no dots here\n");
			fprintf(f, "Third line... and more\n");
			fprintf(f, "Last line. End.\n");
			fclose(f);

			int i = 0, j = 0;
			Assert::AreEqual(1, FindFourthDotFromEnd(fname, &i, &j));
			Assert::AreEqual(3, i);
			Assert::AreEqual(12, j);
		}

		TEST_METHOD(TestMethod2)
		{
			// у файлі лише три крапки – функція має повернути 0
			const char* fname = "test11_1c_few.txt";
			FILE* f = fopen(fname, "w");
			fprintf(f, "Only. Three. Dots.\n");
			fclose(f);

			int i = 0, j = 0;
			Assert::AreEqual(0, FindFourthDotFromEnd(fname, &i, &j));
		}
	};
}
