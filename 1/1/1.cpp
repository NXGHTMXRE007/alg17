#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <clocale>

using namespace std;

// Вычисление префикс-функции для широкой строки
vector<int> computePrefixFunction(const wstring& pattern) {
    int m = static_cast<int>(pattern.length());
    vector<int> pi(m, 0);
    // Заполняем массив
    for (int i = 1; i < m; ++i) {
        int j = pi[i - 1];
        while (j > 0 && pattern[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (pattern[i] == pattern[j]) {
            ++j;
        }
        pi[i] = j;
    }
    // Возвращаем полностью вычисленный массив
    return pi;
}

// Поиск всех вхождений образца в текст (КМП)
vector<int> kmpSearch(const wstring& text, const wstring& pattern) {
    vector<int> positions;
    int n = static_cast<int>(text.length());
    int m = static_cast<int>(pattern.length());

    if (m == 0 || m > n) return positions;

    vector<int> pi = computePrefixFunction(pattern);
    int j = 0; 
    // Проходим по всему тексту
    for (int i = 0; i < n; ++i) {
        while (j > 0 && text[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (text[i] == pattern[j]) {
            ++j;
        }
        if (j == m) {
            positions.push_back(i - m + 1);
            j = pi[j - 1];                  
        }
    }
    // Возвращаем вектор со всеми найденными индексами
    return positions;
}
//Bывод частотного словаря
void printCharFrequency(const string& s) {
    unordered_map<char, int> freq;
    for (char ch : s) {
        freq[ch]++;
    }

    cout << "Частотный словарь символов для \"" << s << "\":\n";
    for (const auto& [ch, count] : freq) {
        cout << "  '" << ch << "' : " << count << "\n";
    }
}

int main() {
    setlocale(LC_ALL, ""); 
    wstring text = L"привет мир, привет алгоритм, привет студент";
    wstring pattern = L"привет";

    vector<int> pos = kmpSearch(text, pattern);

    wcout << L"Текст:   " << text << L"\n";
    wcout << L"Образец: " << pattern << L"\n";
    wcout << L"Позиции вхождений: ";
    for (int p : pos) {
        wcout << p << L" ";
    }
    wcout << L"\n\n";

    string sample = "abracadabra";
    printCharFrequency(sample);

    return 0;
}