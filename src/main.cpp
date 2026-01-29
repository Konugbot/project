/*
g++ -std=c++17 -o language_detector main.cpp language_detector.cpp language_profile.cpp

./language_detector
*/

#include <iostream>
#include <fstream> //file
#include <filesystem>  // работа с файловой системой (C++17)
#include <unordered_map>  // хеш-таблицы для быстрого доступа
#include <unordered_set>  // множества без дубликатов  
#include <regex>  // регулярные выражения для обработки текста
#include <vector>  // динамические массивы
#include <cmath> //математические функции (sqrt, pow)
#include <numeric> //математические операции (accumulate)
#include <iomanip>  // форматирование вывода
#include <locale>

#include "language_profile.hpp"
#include "language_detector.hpp"

using namespace std;

void setRussianLocale() {
    try {
        // Устанавливаем русскую локаль для консоли
        locale::global(locale("ru_RU.UTF-8"));
        cout.imbue(locale("ru_RU.UTF-8"));
        cerr.imbue(locale("ru_RU.UTF-8"));
    } catch (const exception& e) {
        cerr << "Не удалось установить русскую локаль: " << e.what() << endl;
    }
}

int main() {
    setRussianLocale();
    
    // Хэш таблицы для хранения частот символов
    unordered_map<char, vector<double>> java_char_freqs;
    unordered_map<char, CharStats> java_stats;

    unordered_map<char, vector<double>> cpp_char_freqs;
    unordered_map<char, CharStats> cpp_stats;

    unordered_map<char, vector<double>> python_char_freqs;
    unordered_map<char, CharStats> python_stats;

    LanguageProfile java_profile("kw/java_kw.txt"); 
    LanguageProfile cpp_profile("kw/cpp_kw.txt"); 
    LanguageProfile python_profile("kw/python_kw.txt"); 

    cout << "Обработка Java-файлов..." << endl;
    java_profile.processLanguageDirectory("test/test_java",
                                         java_char_freqs, //ссылка на map для сбора частот
                                         java_stats, // ссылка на map для итоговой статистики 
                                         ".txt",
                                         "Java");

    cout << "Обработка C++ файлов..." << endl;
    cpp_profile.processLanguageDirectory("test/test_cpp",
                                         cpp_char_freqs,
                                         cpp_stats,
                                         ".txt",
                                         "C++");

    cout << "Обработка Python файлов..." << endl;
    python_profile.processLanguageDirectory("test/test_python",
                                           python_char_freqs,
                                           python_stats,
                                           ".txt",
                                           "Python");

    LanguageDetector detector(java_profile, cpp_profile, python_profile);

    cout << "Результаты определения языка по тестовому файлу в папке test: " << detector.testFile("test/test_code_1.txt", java_stats, cpp_stats, python_stats) << endl;
    //cout << "Результаты определения языка по тестовому файлу в папке test: " << detector.testFile("test/test_code_2.txt", java_stats, cpp_stats, python_stats) << endl;
    //cout << "Результаты определения языка по тестовому файлу в папке test: " << detector.testFile("test/test_code_3.txt", java_stats, cpp_stats, python_stats) << endl;
    //cout << "Результаты определения языка по тестовому файлу в папке test: " << detector.testFile("test/test_code_4.txt", java_stats, cpp_stats, python_stats) << endl;

    return 0;
}
