#include "pch.h"
#include "CppUnitTest.h"
#include "../ПКР3.6/ПКР3.6.cpp" // Шлях до вашого головного файлу

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest
{
	TEST_CLASS(QueueTests)
	{
	public:

		TEST_METHOD(TestEnqueueAndMinMax)
		{
			Queue q;
			// Тестові дані
			enqueue(q, "cat");      // довжина 3 (min)
			enqueue(q, "elephant"); // довжина 8 (max)
			enqueue(q, "dog");      // довжина 3 (ще один min)

			int minIdx, maxIdx;
			findMinMaxIndices(q, minIdx, maxIdx);

			// Перевірка індексів
			Assert::AreEqual(0, minIdx); // Перше найкоротше
			Assert::AreEqual(1, maxIdx); // Найдовше

			clearQueue(q);
		}

		TEST_METHOD(TestCopyBetween)
		{
			Queue q;
			enqueue(q, "1"); // idx 0 (min)
			enqueue(q, "2"); // idx 1 (між ними)
			enqueue(q, "3"); // idx 2 (між ними)
			enqueue(q, "longword"); // idx 3 (max)

			int minIdx = 0;
			int maxIdx = 3;

			Queue result = copyBetween(q, minIdx, maxIdx);

			// Перевіряємо, чи скопіювалося 4 елементи (включаючи межі)
			int count = 0;
			Node* curr = result.head;
			while (curr) {
				count++;
				curr = curr->next;
			}

			Assert::AreEqual(4, count);
			Assert::AreEqual(string("1"), result.head->data);
			Assert::AreEqual(string("longword"), result.tail->data);

			clearQueue(q);
			clearQueue(result);
		}
	};
}