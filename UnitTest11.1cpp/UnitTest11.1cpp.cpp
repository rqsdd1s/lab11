#include "pch.h"
#include "CppUnitTest.h"
#include "../lab11.1cpp/lab11.1cpp.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest11_1cpp
{
	TEST_CLASS(UnitTest11_1cpp)
	{
	public:

		TEST_METHOD(TestMethod1)
		{
			// тестовий файл: крапки у позиціях
			// (1,6) (1,27) (3,11) (3,12) (3,13) (4,10) (4,15)
			// четверта від кінця крапка – (3,12)
			char fname[] = "test11_1cpp.txt";
			{
				ofstream f(fname);
				f << "Hello. This is a test file." << endl;
				f << "Second line, no dots here" << endl;
				f << "Third line... and more" << endl;
				f << "Last line. End." << endl;
			}                                 // тут файл закривається

			int i = 0, j = 0;
			Assert::IsTrue(FindFourthDotFromEnd(fname, i, j));
			Assert::AreEqual(3, i);
			Assert::AreEqual(12, j);
		}

		TEST_METHOD(TestMethod2)
		{
			// у файлі лише три крапки – функція має повернути false
			char fname[] = "test11_1cpp_few.txt";
			{
				ofstream f(fname);
				f << "Only. Three. Dots." << endl;
			}

			int i = 0, j = 0;
			Assert::IsFalse(FindFourthDotFromEnd(fname, i, j));
		}
	};
}
