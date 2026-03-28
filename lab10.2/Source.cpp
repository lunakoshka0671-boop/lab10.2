#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
using namespace std;

// 1. Зчитування тексту з файлу
bool ReadFromFile(const char* filename, char* str, int size) {
    ifstream fin(filename);

    if (!fin)
        return false;

    fin.read(str, size - 1);
    str[fin.gcount()] = '\0';

    fin.close();
    return true;
}

// 2. Запис тексту у файл
bool WriteToFile(const char* filename, const char* str) {
    ofstream fout(filename);

    if (!fout)
        return false;

    fout << str;
    fout.close();
    return true;
}

// 3. Перевірка на вкладені дужки
bool HasNestedBrackets(const char* str) {
    int level = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '(') {
            level++;
            if (level > 1)
                return true;
        }
        else if (str[i] == ')') {
            level--;
        }
    }

    return false;
}

// 4. Видалення груп символів між дужками
void RemoveBracketGroups(const char* source, char* result) {
    int i = 0, j = 0;
    bool skip = false;

    while (source[i] != '\0') {
        if (source[i] == '(') {
            skip = true;
        }
        else if (source[i] == ')') {
            skip = false;
        }
        else if (!skip) {
            result[j++] = source[i];
        }
        i++;
    }

    result[j] = '\0';
}

int main() {
    char source[1000];
    char result[1000];

    if (!ReadFromFile("t1.txt", source, 1000)) {
        cout << "Cannot open file t1.txt" << endl;
        return 1;
    }

    if (HasNestedBrackets(source)) {
        cout << "Error: nested brackets detected." << endl;
        return 1;
    }

    RemoveBracketGroups(source, result);

    if (!WriteToFile("t2.txt", result)) {
        cout << "Cannot write to file t2.txt" << endl;
        return 1;
    }

    cout << "Done. Result was written to t2.txt" << endl;

    return 0;
}