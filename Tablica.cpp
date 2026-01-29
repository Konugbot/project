#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <iomanip>
#include <cctype>
#include <cmath>
#include <stack>
#include <algorithm>
#include <climits>
#include <cfloat>
#include <stdexcept>
#include <windows.h>  
#include <conio.h>

using namespace std;

void setRussianLocale() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
}

// Определение структуры для хранения информации о типе данных
struct TypeInfo {
    int bytes;      // Размер типа в байтах
    string range;   // Диапазон допустимых значений в виде строки
};

// Определение структуры для хранения информации о переменной
struct VariableInfo {
    string type;    // Название типа переменной
    TypeInfo typeInfo; // информация (размер и диапазон)
    bool hasValue;  // Флаг было ли присвоено значение
    double value;   // Текущ знач переменной (double для универсальности)
};

// Создание таблицы типов (map), где ключ - название типа, значение - TypeInfo
map<string, TypeInfo> typeTable = {
    {"char", {1, "-128...127"}},  // 1 байт, диапазон для char
    {"unsigned char", {1, "0...255"}},  // 1 байт, только положительные значения
    {"short", {2, "-32768...32767"}},  
    {"unsigned short", {2, "0...65535"}},
    // 32-битные целые
    {"int", {4, "-2147483648...2147483647"}},  
    {"unsigned int", {4, "0...4294967295"}},
    {"long", {4, "-2147483648...2147483647"}},  
    {"unsigned long", {4, "0...4294967295"}},
    // 64-битные целые
    {"long long", {8, "-9223372036854775808...9223372036854775807"}},
    {"unsigned long long", {8, "0...18446744073709551615"}},
    
    {"float", {4, "1.17549e-38...3.40282e+38"}},
    {"double", {8, "2.22507e-308...1.79769e+308"}},
    {"long double", {16, "3.3621e-4932...1.18973e+4932"}}
};

// Глобальная таблица (map) для хранения всех объявленных переменных
map<string, VariableInfo> variables;

// Функция для удаления пробельных символов с обоих концов строки
string trim(const string& s) {
    // Находим первый символ, не являющийся пробельным
    size_t start = s.find_first_not_of(" \t\r\n");

    // Если выше нет, возвращаем пустую стр
    if (start == string::npos) return "";

    // последний символ
    size_t end = s.find_last_not_of(" \t\r\n");

    // Возвращаем подстроку от первого до последнего
    return s.substr(start, end - start + 1);
}

// Функция для разделения строки на отдельные слова (по пробельным символам)
vector<string> splitWords(const string& s) {
    vector<string> words;  //для хранения результата

    istringstream iss(s);

    string word;

    // Поочередно извлекаем слова из потока (разделитель - пробелы)
    while (iss >> word) {
        // Добавляем каждое слово в вектор
        words.push_back(word);
    }

    return words;
}

// Функция для разделения строки на подстроки по запятым
vector<string> splitByComma(const string& s) {
    vector<string> tokens;

    string token;

    istringstream ss(s);

    // Читаем поток до разделитель ','
    while (getline(ss, token, ',')) {
        tokens.push_back(trim(token));
    }

    return tokens;
}

// Функция возвращает приоритет арифметической операции
int precedence(char op) {
    // низкий приоритет (1)
    if (op == '+' || op == '-') return 1;

    if (op == '*' || op == '/') return 2;

    // Для остальных случаев возвр 0 (для скобок)
    return 0;
}

// Функция применяет арифметическую операцию к двум числам
double applyOp(double a, double b, char op) {
    
    switch (op) {
    case '+': return a + b;
    case '-': return a - b;
    case '*': return a * b;
    case '/':
        // Защита от деления на ноль - возвращаем 0
        return b != 0 ? a / b : 0;
    }

    return 0;
}

// Функция для вычисления значения математического выражения
bool evaluateExpression(const string& expr, double& result) {
    // Создаем копию входной строки для модификации
    string s = expr; //   строка с выражением для вычисления

    for (const auto& v : variables) {
        size_t pos = 0; // Позиция для поиска имени переменной в строке

        // Ищем все вхождения имени текущей переменной в строке выражения
        while ((pos = s.find(v.first, pos)) != string::npos) {
            bool leftOk = (pos == 0) || (!isalnum(s[pos - 1]) && s[pos - 1] != '_');
            bool rightOk = (pos + v.first.length() == s.size()) ||
                (!isalnum(s[pos + v.first.length()]) &&
                    s[pos + v.first.length()] != '_');

            if (leftOk && rightOk) {
                if (!v.second.hasValue) {
                    return false;
                }

                ostringstream valStr;// Создаём строковый поток вывода
                valStr << fixed << setprecision(6) << v.second.value;

                // Заменяем имя переменной на ее значение в строке выражения
                s.replace(pos, v.first.length(), valStr.str());

                // Сдвигаем позицию за вставленное значение
                pos += valStr.str().length();
            }
            else {
                // Если это часть другого имени - пропускаем
                pos += v.first.length();
            }
        }
    }
    // Создаем стек для хранения числовых значений
    stack<double> values;

    // Создаем стек для хранения операторов и скобок
    stack<char> ops;

    // Проходим по каждому символу строки выражения
    for (size_t i = 0; i < s.length(); ++i) {
        // Пропускаем пробельные символы
        if (isspace(s[i])) continue;

        // Если встретили открывающую скобку
        if (s[i] == '(') {
            ops.push(s[i]);  // Помещаем в стек операторов
        }
        else if (isdigit(s[i]) || s[i] == '.' ||
            (s[i] == '-' && (i == 0 || s[i - 1] == '(' ||
                s[i - 1] == '+' || s[i - 1] == '-' ||
                s[i - 1] == '*' || s[i - 1] == '/'))) {
            string val;  // Строка для накопления числа

            if (s[i] == '-') val += s[i++];

            while (i < s.length() && (isdigit(s[i]) || s[i] == '.')) {
                val += s[i++];
            }
            --i;  // Возвращаемся на один символ назад

            // Преобразуем собранную строку в число и помещаем в стек значений
            values.push(stod(val));
        }
        else if (s[i] == ')') {
            // Выполняем все операции, пока не дойдем до открывающей скобки
            while (!ops.empty() && ops.top() != '(') {
                double val2 = values.top(); values.pop();
                double val1 = values.top(); values.pop();
                char op = ops.top(); ops.pop();
                values.push(applyOp(val1, val2, op));
            }
            if (!ops.empty()) ops.pop();
        }
        else {
            // Выполняем операции с более высоким или равным приоритетом
            while (!ops.empty() && precedence(ops.top()) >= precedence(s[i])) {
                double val2 = values.top(); values.pop();
                double val1 = values.top(); values.pop();
                char op = ops.top(); ops.pop();
                values.push(applyOp(val1, val2, op));
            }
            ops.push(s[i]);
        }
    }

    // Выполняем оставшиеся операции в стеке
    while (!ops.empty()) {
        double val2 = values.top(); values.pop();
        double val1 = values.top(); values.pop();
        char op = ops.top(); ops.pop();
        values.push(applyOp(val1, val2, op));
    }

    result = values.top();
    return true;
}

// Функция обработки объявления переменных
void processDeclaration(const string& line) {
    vector<string> words = splitWords(line);

    if (words.empty()) return;

    // Переменные для хранения информации о типе
    string typeCandidate = "";
    TypeInfo typeInfo;
    bool typeFound = false;

    // Проверяем двухсловные типы
    if (words.size() >= 2) {
        string twoWords = words[0] + " " + words[1];

        if (typeTable.find(twoWords) != typeTable.end()) {
            typeCandidate = twoWords;
            typeInfo = typeTable[twoWords];
            typeFound = true;
        }
    }

    // Если двухсловный тип не найден, проверяем однсловные
    if (!typeFound) {
        if (typeTable.find(words[0]) != typeTable.end()) {
            typeCandidate = words[0];
            typeInfo = typeTable[words[0]];
            typeFound = true;
        }
    }

    // Если тип найден
    if (typeFound) {
        size_t pos = line.find(typeCandidate);
        if (pos == string::npos) return;

        string varsPart = line.substr(pos + typeCandidate.length());
        varsPart = trim(varsPart);  // Обрезаем пробелы

        // Разбиваем список переменных по запятым
        vector<string> vars = splitByComma(varsPart);

        // Обрабатываем каждую переменную
        for (string& var : vars) {
            // Проверяем, есть ли присваивание значения
            size_t eqPos = var.find('=');

            if (eqPos != string::npos) {
                // Разделяем имя переменной и значение
                string name = trim(var.substr(0, eqPos));
                string valStr = trim(var.substr(eqPos + 1));

                try {
                    // преобразуем строку значения в число
                    double val = stod(valStr);
                    variables[name] = { typeCandidate, typeInfo, true, val };
                }
                catch (...) {
                    variables[name] = { typeCandidate, typeInfo, false, 0.0 };
                }
            }
            else {
                // Если присваивания нет - сохраняем переменную без значения
                string name = trim(var);
                variables[name] = { typeCandidate, typeInfo, false, 0.0 };
            }
        }
    }
}

// Функция обработки оператора присваивания
void processAssignment(const string& line) {
    size_t eqPos = line.find('=');

    if (eqPos == string::npos) return;

    string varName = trim(line.substr(0, eqPos));

    string expr = trim(line.substr(eqPos + 1));

    if (variables.find(varName) != variables.end()) {
        double result;  // Переменная для хранения результата вычислений

        if (evaluateExpression(expr, result)) {
            // Если вычисление успешно - сохраняем результат
            variables[varName].value = result;
            variables[varName].hasValue = true;  // Устанавливаем флаг наличия значения
        }
        else {
            variables[varName].hasValue = false;
        }
    }
}

// Функция вывода таблицы
void printVariablesTable(const string& line) {
    
    cout << "\nПосле обработки строки: " << line << "\n";

    cout << left << setw(12) << "Переменная" << setw(18) << "Тип"
        << setw(8) << "Байты" << setw(32) << "Диапазон" << "Значение\n";

    cout << string(70, '-') << "\n";

    for (const auto& v : variables) {
        cout << left << setw(12) << v.first << setw(18) << v.second.type
            << setw(8) << v.second.typeInfo.bytes << setw(32) << v.second.typeInfo.range;

        if (!v.second.hasValue) {
            cout << "NULL\n";  // Выводим NULL если значения нет
        }
        else {
            string t = v.second.type;
            bool isIntType = t.find("int") != string::npos ||
                t.find("char") != string::npos ||
                t.find("short") != string::npos;

            if (isIntType) {
                cout << (int)(v.second.value) << "\n";
            }
            else {
                cout << fixed << setprecision(6) << v.second.value << "\n";
            }
        }
    }
    cout << "\n";
}

// Главная функция программы
int main() {
    
    setRussianLocale();
    ifstream inputFile("input.txt");

    if (!inputFile) {
        cerr << "Ошибка: Не удалось открыть файл input.txt" << endl;
        return 1;
    }

    // Объявляем переменную для хранения текущей строки
    string line;

    while (getline(inputFile, line)) {
        line = trim(line);

        if (line.empty()) continue;

        if (line.back() == ';') line.pop_back();

        try {
            bool isDeclaration = false;

            for (const auto& type : typeTable) {
                if (line.find(type.first) == 0) {
                    isDeclaration = true;
                    break;
                }
            }

            if (isDeclaration) {
                processDeclaration(line);
            }
            else if (line.find('=') != string::npos) {
                processAssignment(line);
            }

            printVariablesTable(line);

            cout << "Нажать для продолжения...";
            system("pause");
            cout << "\n";

        }
        catch (const exception& e) {
            cerr << "Ошибка при обработке строки: " << line << "\n" << e.what() << endl;
        }
    }

    cout << "Анализ завершен." << endl;

    return 0;
}