//Защита от повторного включения
#ifndef LANGUAGE_DETECTOR_HPP
#define LANGUAGE_DETECTOR_HPP

#include <iostream>
#include <fstream>
#include <unordered_map>
#include <string>
#include "language_profile.hpp"

class LanguageDetector {
public:
    LanguageDetector(const LanguageProfile& java_profile,
                     const LanguageProfile& cpp_profile,
                     const LanguageProfile& python_profile);
    // Основной метод для тестирования файла
    std::string testFile(const std::string& file_path,
                         const std::unordered_map<char, CharStats>& java_stats,
                         const std::unordered_map<char, CharStats>& cpp_stats,
                         const std::unordered_map<char, CharStats>& python_stats);

private:
    const LanguageProfile& java_profile;
    const LanguageProfile& cpp_profile;
    const LanguageProfile& python_profile;
};

#endif
