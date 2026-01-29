#include "language_detector.hpp"
#include <regex>
#include <cmath>
#include <iomanip>
#include <locale>

using namespace std;

LanguageDetector::LanguageDetector(const LanguageProfile& java_profile, 
                                 const LanguageProfile& cpp_profile,
                                 const LanguageProfile& python_profile)
    : java_profile(java_profile), cpp_profile(cpp_profile), python_profile(python_profile) {}

string LanguageDetector::testFile(const string& file_path,
                                 const unordered_map<char, CharStats>& java_stats,
                                 const unordered_map<char, CharStats>& cpp_stats,
                                 const unordered_map<char, CharStats>& python_stats) {
    ifstream file(file_path);
    if (!file.is_open()) {
        return "Не удалось открыть файл";
    }
    
    string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>()); // Читаем все содержимое файла в строку
    file.close();

    regex token_regex(R"(\b\w+\b)");
    sregex_iterator tokens_begin(content.begin(), content.end(), token_regex);
    sregex_iterator tokens_end;

    unordered_set<string> unique_keywords;
    for (sregex_iterator i = tokens_begin; i != tokens_end; ++i) {
        string token = i->str();
        if (java_profile.getKeywords().find(token) != java_profile.getKeywords().end() ||
            cpp_profile.getKeywords().find(token) != cpp_profile.getKeywords().end() ||
            python_profile.getKeywords().find(token) != python_profile.getKeywords().end()) {
            unique_keywords.insert(token); // Добавляем в множество уникальных слов
        }
    }

    // Подсчитываем количество каждого символа в ключевых словах
    unordered_map<char, int> char_counts;
    for (const auto& keyword : unique_keywords) {
        for (char c : keyword) {
            char_counts[c]++;
        }
    }

    int total_chars = 0;
    for (const auto& pair : char_counts) {
        total_chars += pair.second; // Суммируем количества
    }
    if (total_chars == 0) {
        return "Не распознан";
    }

    double java_score = 0, cpp_score = 0, python_score = 0;
    // Для каждого символа вычисляем штраф для каждого языка
    for (const auto& pair : char_counts) {
        char c = pair.first;
        // Вычисляем частоту символа в тестовом файле
        double freq = static_cast<double>(pair.second) / total_chars;

        //Java
        double java_penalty = 0;
        auto java_it = java_stats.find(c); // Ищем символ в статистике Java
        if (java_it != java_stats.end()) { //Если такой есть
            if (freq < java_it->second.lower) { //ниже нижней границы
                java_penalty = pow(java_it->second.lower - freq, 2); //квадратичный штраф
            } else if (freq > java_it->second.upper) {
                java_penalty = pow(freq - java_it->second.upper, 2);
            }
        } else {
            java_penalty = 1.0;
        }

        //C++
        double cpp_penalty = 0;
        auto cpp_it = cpp_stats.find(c);
        if (cpp_it != cpp_stats.end()) {
            if (freq < cpp_it->second.lower) {
                cpp_penalty = pow(cpp_it->second.lower - freq, 2);
            } else if (freq > cpp_it->second.upper) {
                cpp_penalty = pow(freq - cpp_it->second.upper, 2);
            }
        } else {
            cpp_penalty = 1.0;
        }

        //Python
        double python_penalty = 0;
        auto python_it = python_stats.find(c);
        if (python_it != python_stats.end()) {
            if (freq < python_it->second.lower) {
                python_penalty = pow(python_it->second.lower - freq, 2);
            } else if (freq > python_it->second.upper) {
                python_penalty = pow(freq - python_it->second.upper, 2);
            }
        } else {
            python_penalty = 1.0;
        }

        java_score += java_penalty;
        cpp_score += cpp_penalty;
        python_score += python_penalty;
    }

    // Нормализация
    java_score /= total_chars;
    cpp_score /= total_chars;
    python_score /= total_chars;

    // Поиск языка с минимальным штрафом
    double min_score = min({java_score, cpp_score, python_score});
    
    if (min_score == java_score) {
        return "Java";
    } else if (min_score == cpp_score) {
        return "C++";
    } else if (min_score == python_score) {
        return "Python";
    } else {
        return "Не распознан";
    }
}