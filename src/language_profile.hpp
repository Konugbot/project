//Защита от повторного включения
#ifndef LANGUAGE_PROFILE_HPP
#define LANGUAGE_PROFILE_HPP

#include <iostream>
#include <fstream>
#include <filesystem>
#include <unordered_map>
#include <unordered_set> // множества без дубликатов  
#include <regex>
#include <vector>
#include <string>

struct CharStats {
    double mean;      // Средняя частота
    double variance;  // Дисперсия
    double lower;
    double upper;
};

struct FileStats {
    double mean;
    double variance;
    double lower;
    double upper;
};

class LanguageProfile {
public:
    LanguageProfile(const std::string& keywords_file_path);
    void loadKeywords(const std::string& file_path);

    FileStats processFile(const std::string& file_path, 
                         std::unordered_map<char, std::vector<double>>& char_freqs_map,
                         std::ofstream& file_out);
    
    void calculateCharStats(const std::unordered_map<char, std::vector<double>>& freq_map,
                           std::unordered_map<char, CharStats>& stats_map);
    
    void processLanguageDirectory(const std::string& dir_path, //путь к директории с файлами
                                 std::unordered_map<char, std::vector<double>>& char_freqs_map, //char_freqs_map - для накопления частот (выход)
                                 std::unordered_map<char, CharStats>& stats_map, //stats_map - для итоговой статистики (выход)
                                 const std::string& file_extension, //file_extension - расширение обрабатываемых файлов
                                 const std::string& language_name);

    const std::unordered_set<std::string>& getKeywords() const { return keywords; } //возвращает ссылку на множество

private:
    std::unordered_set<std::string> keywords;
    
    void write_stats_to_file(const std::unordered_map<char, CharStats>& stats_map,
                           const std::string& file_path,
                           const std::string& title,
                           bool verbose = false) const;
};

#endif