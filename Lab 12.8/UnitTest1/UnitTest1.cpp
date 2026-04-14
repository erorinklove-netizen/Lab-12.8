#include "pch.h"
#include "CppUnitTest.h"
#include "D:\education\Lab 12.8\Lab 12.8.cpp" // Вкажіть шлях до вашого файлу з кодом

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace LabUnitTests
{
	TEST_CLASS(LabUnitTests)
	{
	public:

		TEST_METHOD(TestFilterForbiddenCount)
		{
			// Arrange - Налаштування даних
			List mainList;
			List filteredList;

			// Додаємо 3 елементи, з яких 2 мають доступ FORBIDDEN
			addElement(mainList, "file1.txt", 1.0, "2026-01-01", FORBIDDEN);
			addElement(mainList, "file2.txt", 2.0, "2026-01-02", READ);
			addElement(mainList, "file3.txt", 3.0, "2026-01-03", FORBIDDEN);

			// Act - Виконання дії
			int count = filterAndCountForbidden(mainList, filteredList);

			// Assert - Перевірка результату
			Assert::AreEqual(2, count); // Очікуємо 2 заборонених файли

			// Додаткова перевірка: чи справді в новому списку перший елемент - "file1.txt"
			Assert::AreEqual(string("file1.txt"), filteredList.head->name);

			// Cleanup
			clearMemory(mainList);
			clearMemory(filteredList);
		}

		TEST_METHOD(TestEmptyList)
		{
			// Перевірка роботи з порожнім списком
			List mainList;
			List filteredList;

			int count = filterAndCountForbidden(mainList, filteredList);

			Assert::AreEqual(0, count);
			Assert::IsNull(filteredList.head);
		}
	};
}