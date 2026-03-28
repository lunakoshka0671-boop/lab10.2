#include "pch.h"
#include "CppUnitTest.h"
#include "../lab10.2/Source.cpp"
#include <cstring>
#include <fstream>
#include <cstdio>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace BracketTests
{
    TEST_CLASS(BracketTests)
    {
    public:

        TEST_METHOD(TestHasNestedBrackets_True)
        {
            const char str[] = "abc(de(fg))h";
            bool result = HasNestedBrackets(str);

            Assert::IsTrue(result);
        }

        TEST_METHOD(TestHasNestedBrackets_False)
        {
            const char str[] = "abc(def)gh(12)k";
            bool result = HasNestedBrackets(str);

            Assert::IsFalse(result);
        }

        TEST_METHOD(TestRemoveBracketGroups_OneGroup)
        {
            const char source[] = "abc(def)gh";
            char result[100];

            RemoveBracketGroups(source, result);

            Assert::IsTrue(strcmp(result, "abcgh") == 0);
        }

        TEST_METHOD(TestRemoveBracketGroups_MultipleGroups)
        {
            const char source[] = "ab(cd)ef(12)gh";
            char result[100];

            RemoveBracketGroups(source, result);

            Assert::IsTrue(strcmp(result, "abefgh") == 0);
        }

        TEST_METHOD(TestRemoveBracketGroups_NoBrackets)
        {
            const char source[] = "abcdefgh";
            char result[100];

            RemoveBracketGroups(source, result);

            Assert::IsTrue(strcmp(result, "abcdefgh") == 0);
        }

        TEST_METHOD(TestWriteToFile_And_ReadFromFile)
        {
            const char* fileName = "test_file.txt";
            const char* text = "abc(def)gh";
            char buffer[100];

            bool writeOk = WriteToFile(fileName, text);
            Assert::IsTrue(writeOk);

            bool readOk = ReadFromFile(fileName, buffer, 100);
            Assert::IsTrue(readOk);

            Assert::IsTrue(strcmp(buffer, text) == 0);

            remove(fileName);
        }

        TEST_METHOD(TestReadFromFile_NonExistingFile)
        {
            char buffer[100];
            bool result = ReadFromFile("no_such_file.txt", buffer, 100);

            Assert::IsFalse(result);
        }

        TEST_METHOD(TestFullProcessingWithoutNestedBrackets)
        {
            const char* fileIn = "t1_test.txt";
            const char* text = "ab(cd)ef(12)gh";
            char source[100];
            char result[100];

            ofstream fout(fileIn);
            fout << text;
            fout.close();

            bool readOk = ReadFromFile(fileIn, source, 100);
            Assert::IsTrue(readOk);

            bool nested = HasNestedBrackets(source);
            Assert::IsFalse(nested);

            RemoveBracketGroups(source, result);
            Assert::IsTrue(strcmp(result, "abefgh") == 0);

            remove(fileIn);
        }

        TEST_METHOD(TestFullProcessingWithNestedBrackets)
        {
            const char* fileIn = "t1_nested.txt";
            const char* text = "abc(de(fg))h";
            char source[100];

            ofstream fout(fileIn);
            fout << text;
            fout.close();

            bool readOk = ReadFromFile(fileIn, source, 100);
            Assert::IsTrue(readOk);

            bool nested = HasNestedBrackets(source);
            Assert::IsTrue(nested);

            remove(fileIn);
        }
    };
}
