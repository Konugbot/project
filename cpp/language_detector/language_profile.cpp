#include "language_profile.hpp"
#include <numeric>
#include <cmath>
#include <iomanip>
#include <limits> //для работы с предельными значениями чисел
#include <locale>

using namespace std;

LanguageProfile::LanguageProfile(const string& keywords_file_path) : keywords() {
    loadKeywords(keywords_file_path);
}

void LanguageProfile::loadKeywords(const string& file_path) {
    ifstream file(file_path); // Создаем объект для чтения файла
    string line;
    if (file.is_open()) {
        while (getline(file, line)) {
            line.erase(line.find_last_not_of(" \n\r\t") + 1);
            if (!line.empty()) {
                keywords.insert(line);
            }
        }
        file.close();
    } else {
        cerr << "Не удалось открыть файл ключевых слов: " << file_path << endl;
    }
}

//метод обработки одного файла и выч стат
FileStats LanguageProfile::processFile(const string& file_path,
                                     unordered_map<char, vector<double>>& char_freqs_map,
                                     ofstream& file_out) {
    ifstream file(file_path);
    if (!file.is_open()) {
        cerr << "Не удалось открыть файл: " << file_path << endl;
        return {0.0, 0.0, 0.0, 0.0};
    }
    
    //читаем все содержимое файла в строку
    string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();

    // Определение типа языка для обработки комментариев
    bool is_python = (keywords.find("and") != keywords.end() && keywords.find("as") != keywords.end());
    bool is_java = (keywords.find("abstract") != keywords.end());
    
    // Удаление комментариев в зависимости от языка
    if (is_python) {
        regex single_line("#.*");
        content = regex_replace(content, single_line, "");
        
        regex triple_double(R"(""".*?""")");
        regex triple_single(R"('''.*?''')");
        content = regex_replace(content, triple_double, " ");
        content = regex_replace(content, triple_single, " ");
    } 
    else if (is_java) {
        regex single_line("//.*");
        content = regex_replace(content, single_line, "");

        regex block_comment("/\\*[^*]*\\*+(?:[^/*][^*]*\\*+)*/");
        content = regex_replace(content, block_comment, "");
    } 
    else {
        regex single_line("//.*");
        content = regex_replace(content, single_line, "");

        regex block_comment("/\\*[^*]*\\*+(?:[^/*][^*]*\\*+)*/");
        content = regex_replace(content, block_comment, "");
    }

    //строковые литералы
    regex string_literals(R"(".*?"|'.*?')");
    content = regex_replace(content, string_literals, " ");

    regex token_regex(R"(\b\w+\b)"); // для слов
    //Итератор регулярных выражений
    sregex_iterator tokens_begin(content.begin(), content.end(), token_regex);
    sregex_iterator tokens_end;

    unordered_set<string> unique_keywords; // Множество для уникальных ключевых слов
    for (sregex_iterator i = tokens_begin; i != tokens_end; ++i) {
        string token = i->str();
        if (keywords.find(token) != keywords.end()) {
            unique_keywords.insert(token);
        }
    }

    // Подсчитываем частоту каждого символа в ключевых словах
    unordered_map<char, int> char_counts;
    for (const auto& keyword : unique_keywords) { // Для каждого ключевого слова
        for (char c : keyword) {
            char_counts[c]++;             // ++ счетчик симв
        }
    }

    // Вычисляем общее количество символов
    int total_chars = 0;
    for (const auto& pair : char_counts) {  // Для каждой пары символ-количество
        total_chars += pair.second;       // Суммируем количества
    }
    
    if (total_chars == 0) {
        return {0.0, 0.0, 0.0, 0.0};
    }

    // Вычисляем частоты символов
    vector<double> all_freqs;             //для хранения всех частот
    for (const auto& pair : char_counts) {
        char c = pair.first;
        double freq = static_cast<double>(pair.second) / total_chars;  // Вычисляем частоту
        char_freqs_map[c].push_back(freq);  // Добавляем частоту в общую карту
        all_freqs.push_back(freq);        // Добавляем вектор для статистики
    }

    // Вычисляем среднее значение частот
    double file_mean = accumulate(all_freqs.begin(), all_freqs.end(), 0.0) / all_freqs.size();
    double variance = 0.0;
    
    if (all_freqs.size() > 1) {
        for (double f : all_freqs) {
            variance += (f - file_mean) * (f - file_mean);  // Суммируем квадраты отклонений
        }
        variance /= (all_freqs.size() - 1);  // Вычисляем несмещенную дисперсию
    }

    // Вычисляем 95% доверительный интервал
    double z = 1.96;
    double std_dev = sqrt(variance);      // Стандартное отклонение
    double margin = z * (std_dev / sqrt(all_freqs.size()));  // Погрешность
    double lower = max(0.0, file_mean - margin);  // Нижняя граница (не < 0)
    double upper = min(1.0, file_mean + margin);

    return {file_mean, variance, lower, upper};  //структура со статистикой
}

// Метод вычисления статистики по собранным частотам
void LanguageProfile::calculateCharStats(const unordered_map<char, vector<double>>& freq_map,
                                         unordered_map<char, CharStats>& stats_map) {
    for (const auto& pair : freq_map) {
        char c = pair.first;
        const vector<double>& freqs = pair.second;
        
        if (freqs.empty()) { // Если частот нет
            continue;
        }

        // Вычисляем среднее значение частот
        double mean = accumulate(freqs.begin(), freqs.end(), 0.0) / freqs.size();
        double variance = 0.0;

        if (freqs.size() > 1) {
            for (double f : freqs) {
                variance += (f - mean) * (f - mean);  // Суммируем квадраты отклонений
            }
            variance /= (freqs.size() - 1);  // Несмещенная дисперсия
        }

        // Вычисляем доверительный интервал
        double lower, upper;
        if (freqs.size() > 1) {
            double z = 1.96;
            double std_dev = sqrt(variance);  // Стандартное отклонение
            double margin = z * (std_dev / sqrt(freqs.size()));  // Погрешность
            lower = max(0.0, mean - margin);
            upper = min(1.0, mean + margin);
        } else {
            lower = max(0.0, mean - 0.1);  // Используем фиксированный интервал
            upper = min(1.0, mean + 0.1);
        }

        stats_map[c] = {mean, variance, lower, upper};
    }
}

// Метод обработки всей директории с файлами
void LanguageProfile::processLanguageDirectory(const string& dir_path,
                                              unordered_map<char, vector<double>>& char_freqs_map,
                                              unordered_map<char, CharStats>& stats_map,
                                              const string& file_extension,
                                              const string& language_name) {
    
    if (!filesystem::exists(dir_path)) {
        cerr << "Директория не существует: " << dir_path << endl;
        return;
    }

    int file_count = 0; // Счетчик обработанных файлов
    for (const auto& entry : filesystem::directory_iterator(dir_path)) {
        if (entry.is_regular_file()) {   // Если обычный файл
            string ext = entry.path().extension().string();  // Получаем расширение файла
            if (ext == file_extension) { // Если расширение совпадает
                string filename = entry.path().filename().string();  // Получаем имя файла
                string file_stats_name = language_name + "_" + filename + "_stats.txt";
                ofstream file_stats_file(file_stats_name);  // Открываем

                // Обрабатываем
                FileStats file_stats = processFile(entry.path().string(), char_freqs_map, file_stats_file);

                // В консоль
                cout << "Файл: " << filename << endl;
                cout << "Среднее значение: " << fixed << setprecision(4) << file_stats.mean << endl;
                cout << "Дисперсия: " << fixed << setprecision(4) << file_stats.variance << endl;
                cout << "Доверительный интервал: ["
                     << fixed << setprecision(4) << file_stats.lower << ", "
                     << fixed << setprecision(4) << file_stats.upper << "]" << endl;
                cout << "________________________\n\n";

                // В файл
                unordered_map<char, CharStats> file_stats_map;  // Карта для статистики файла
                calculateCharStats(char_freqs_map, file_stats_map);  // Вычисляем статистику
                write_stats_to_file(file_stats_map, file_stats_name, filename, false);  // Записываем

                file_count++;
            }
        }
    }
    
    if (file_count > 0) {
        calculateCharStats(char_freqs_map, stats_map);  // Вычи общую статистику
        string overall_stats_name = language_name + "_overall_stats.txt";
        write_stats_to_file(stats_map, overall_stats_name, language_name + " Общая", false);
    } else {
        cout << "Файлы не найдены для " << language_name << " в директории: " << dir_path << endl;
    }
}

// Приватный метод для записи статистики в файл
void LanguageProfile::write_stats_to_file(const unordered_map<char, CharStats>& stats_map,
                                       const string& file_path,
                                       const string& title,
                                       bool verbose) const {
    ofstream file(file_path); // Открываем
    if (file.is_open()) {
        file << "Статистика для " << title << "\n";
        file << "========================================\n\n";
        
        if (stats_map.empty()) {
            file << "Статистика недоступна - ключевые слова не найдены или файлы пустые.\n";
        } else {
            for (const auto& pair : stats_map) {
                char c = pair.first;
                const CharStats& stats = pair.second;  // Получаем статистику
                
                file << "Символ: '" << c << "'" << endl;
                file << "Средняя частота: " << fixed << setprecision(6) << stats.mean << endl;
                file << "Дисперсия: " << fixed << setprecision(6) << stats.variance << endl;
                file << "Доверительный интервал: ["
                     << fixed << setprecision(6) << stats.lower << ", "
                     << fixed << setprecision(6) << stats.upper << "]" << endl;
                file << "-----------------------------\n";
            }
            
            file << "\nВсего проанализировано символов: " << stats_map.size() << endl;
        }
        
        file.close();
    } else {
        cerr << "Не удалось открыть файл: " << file_path << " для записи статистики.\n";
    }
}