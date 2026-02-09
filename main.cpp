#include <iostream>
#include <set>
#include <string>
#include <windows.h>
using namespace std;

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    cout << "ЗАДАНИЕ 1, введите последовательность от 1 до 4 или от Т до Х: ";
    string seq;
    getline(cin, seq);

    while (seq.empty()) {
        cout << "Последовательность не может быть пустой.\n";
        cout << "Введите последовательность символов: ";
        getline(cin, seq);
    }

    set<string> symbols;
    bool bukvaorcifra = false;

    for (size_t i = 0; i < seq.length(); i++) {
        unsigned char ch = seq[i];

        if (ch >= '1' && ch <= '4') {
            string digit(1, ch);
            symbols.insert(digit);
            bukvaorcifra = true;
        }
        else if (i + 1 < seq.length()) {
            unsigned char b1 = static_cast<unsigned char>(seq[i]);
            unsigned char b2 = static_cast<unsigned char>(seq[i + 1]);
            bool isRuBukva = false;
            string ruChar;

            if (b1 == 0xD0 && (b2 == 0xA2 || b2 == 0xA3 || b2 == 0xA4 || b2 == 0xA5)) {
                isRuBukva = true;
                ruChar = string(1, b1) + string(1, b2);
            }
            else if (b1 == 0xD1 && (b2 == 0x82 || b2 == 0x83 || b2 == 0x84 || b2 == 0x85)) {
                isRuBukva = true;
                ruChar = string(1, b1) + string(1, b2);
            }

            if (isRuBukva) {
                symbols.insert(ruChar);
                bukvaorcifra = true;
                i++;
            }
        }
    }

    cout << "\nРЕЗУЛЬТАТ задания 1:\n";
    cout << "Исходная последовательность: \"" << seq << "\"\n";

    if (!bukvaorcifra) {
        cout << "Множество пусто\n";
        cout << "В последовательности нет букв от 'Т' до 'Х' и цифр от '1' до '4'\n";
    }
    else {
        cout << "Построенное множество: { ";
        for (const string& s : symbols) {
            cout << s << " ";
        }
        cout << "}\n";
        cout << "Всего элементов: " << symbols.size() << "\n";
    }

    cout << "\n===================================================================================\n";
    cout << "ЗАДАНИЕ 2:\n";
    cout << "Введите строку для проверки: ";

    string str;
    getline(cin, str);

    while (str.empty()) {
        cout << "Строка не может быть пустой\n";
        cout << "Введите строку для проверки: ";
        getline(cin, str);
    }

    set<char> punctSet = { '.', ',', ';', ':', '!', '?', '-', '\"', '\'', '(', ')', '[', ']', '{', '}' };
    bool allPunct = true;

    for (char c: str) {
        if (c == ' ') {
            continue;
        }

        if (punctSet.find(c) == punctSet.end()) {
            allPunct = false;
            break;
        }
    }

    cout << "\nРезультат задания 2: \n";
    cout << "Введенная строка: \"" << str << "\"\n";

    if (allPunct) {
        cout << "Проходка\n";
    }
    else {
        cout << "Непроходка\n";
    }

    int cnt = 0;
    for (char c : str) {
        if (punctSet.find(c) != punctSet.end()) {
            cnt++;
        }
    }

    cout << "Найдено знаков препинания: " << cnt << endl;
    cin.get();
    return 0;
}