#include "pch.h" 
#include "CppUnitTest.h"
#include <cstring> 
#include "../lab6.1.Rec/lab6.1.Rec.cpp"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestForLab6_1_Recursive
{
    TEST_CLASS(TestLabRecursiveFunctions)
    {
    public:
        bool isElementValid(int element)
        {
            return !((element % 2 != 0) && (element % 3 == 0));
        }
        TEST_METHOD(TestConditionLogic)
        {
            //не врах (непарні і кратні 3):
            Assert::IsFalse(isElementValid(3), L"3 should not be counted");
            Assert::IsFalse(isElementValid(9), L"9 should not be counted");

            // врах:
            Assert::IsTrue(isElementValid(2), L"2 should be counted (even)");
            Assert::IsTrue(isElementValid(1), L"1 should be counted (not multiple of 3)");
            Assert::IsTrue(isElementValid(6), L"6 should be counted (even and multiple of 3)");
        }

        TEST_METHOD(TestStandardArrayRecursive)
        {
            const int size = 8;
            int arr[size] = { 1, 3, 4, 6, 9, 8, 15, 10 };

            const int expectedCount = 5;
            const int expectedSum = 29;

            // Перевірка кіл сум 
            Assert::AreEqual(expectedCount, Count(arr, size), L"Recursive Count is incorrect");
            Assert::AreEqual(expectedSum, Sum(arr, size), L"Recursive Sum is incorrect");

            int expectedArr[size] = { 0, 3, 0, 0, 9, 0, 15, 0 };

            ReplaceElementsWithZeros(arr, size);
            Assert::IsTrue(memcmp(arr, expectedArr, size * sizeof(int)) == 0, L"Recursive array replacement is incorrect");
        }

        TEST_METHOD(TestNoMatchesArrayRecursive)
        {
            const int size = 4;
            int arr[size] = { 3, 9, 15, 21 };

            // Перевірка кіл сум
            Assert::AreEqual(0, Count(arr, size), L"Count should be 0");
            Assert::AreEqual(0, Sum(arr, size), L"Sum should be 0");

            // Перевірка заміни
            int expectedArr[size] = { 3, 9, 15, 21 }; 
            ReplaceElementsWithZeros(arr, size);
            Assert::IsTrue(memcmp(arr, expectedArr, size * sizeof(int)) == 0, L"Array should not change");
        }

        TEST_METHOD(TestEmptyArrayRecursive)
        {
            const int size = 0;
            int arr[1] = { 0 };

            Assert::AreEqual(0, Count(arr, size), L"Count for empty array must be 0");
            Assert::AreEqual(0, Sum(arr, size), L"Sum for empty array must be 0");

            ReplaceElementsWithZeros(arr, size);
            Assert::IsTrue(true, L"Empty array operation should complete without crash");
        }
    };
}