#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <sstream>
#include <cctype>
#include <stack>
#include <iomanip>
#include <algorithm>

using namespace std;

// Структура для хранения информации о типе данных
struct TypeInfo {
    int bytes;       // Размер типа в байтах
    string range;    // Диапазон значений типа
};

// Структура для хранения информации о переменной
struct VariableInfo {
    string type;
    TypeInfo typeInfo;
    bool hasValue;
    double value;    // Значение переменной (актуально только если hasValue == true)
};

// Таблица типов с их характеристиками
map<string, TypeInfo> typeTable = {
    {"char", {1, "0...255"}},
    {"unsigned char", {1, "0...255"}},
    {"short", {2, "-32768...32767"}},
    {"unsigned short", {2, "0...65535"}},
    {"int", {4, "-2147483648...2147483647"}},
    {"unsigned int", {4, "0...4294967295"}},
    {"long", {4, "-2147483648...2147483647"}},
    {"unsigned long", {4, "0...4294967295"}},
    {"long long", {8, "-9223372036854775808...9223372036854775807"}},
    {"unsigned long long", {8, "0...18446744073709551615"}},
    {"float", {4, "1.17549e-38...3.40282e+38"}},
    {"double", {8, "2.22507e-308...1.79769e+308"}},
    {"long double", {16, "3.3621e-4932...1.18973e+4932"}}
};

// Функция для удаления пробелов в начале и конце строки
string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

// Функция для разбиения строки на слова по пробелам
vector<string> splitWords(const string& s) {
    vector<string> words;
    istringstream iss(s);
    string word;
    while (iss >> word) {
        words.push_back(word);
    }
    return words;
}

// Функция для разбиения строки по запятым
vector<string> splitByComma(const string& s) {
    vector<string> tokens;
    string token;
    istringstream ss(s);
    while (getline(ss, token, ',')) {
        tokens.push_back(trim(token));
    }
    return tokens;
}

// Функция определения приоритета операторов
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// Функция применения оператора к двум операндам
double applyOp(double a, double b, char op) {
    switch (op) {
    case '+': return a + b;
    case '-': return a - b;
    case '*': return a * b;
    case '/': return b != 0 ? a / b : 0; // Защита от деления на ноль
    }
    return 0;
}

// Функция вычисления арифметического выражения
bool evaluateExpression(const string& expr, const map<string, VariableInfo>& vars, double& result) {
    string s = expr;

    // Заменяем имена переменных на их значения
    for (const auto& v : vars) {
        size_t pos = 0;
        while ((pos = s.find(v.first, pos)) != string::npos) {
            // Проверяем, что это отдельное слово (не часть другого идентификатора)
            bool leftOk = (pos == 0) || (!isalnum(s[pos - 1]) && s[pos - 1] != '_');
            bool rightOk = (pos + v.first.length() == s.size()) || (!isalnum(s[pos + v.first.length()]) && s[pos + v.first.length()] != '_');

            if (leftOk && rightOk) {
                if (!v.second.hasValue) {
                    return false; // Если переменная не имеет значения
                }
                // Заменяем имя переменной на ее значение
                ostringstream valStr;
                valStr << fixed << setprecision(6) << v.second.value;
                s.replace(pos, v.first.length(), valStr.str());
                pos += valStr.str().length();
            }
            else {
                pos += v.first.length();
            }
        }
    }

    // Стек для операндов
    stack<double> values;
    // Стек для операторов
    stack<char> ops;

    // Парсинг и вычисление выражения
    for (size_t i = 0; i < s.length(); ++i) {
        if (isspace(s[i])) continue;

        if (s[i] == '(') {
            ops.push(s[i]);
        }
        else if (isdigit(s[i]) || s[i] == '.') {
            // Считываем число
            string val;
            while (i < s.length() && (isdigit(s[i]) || s[i] == '.')) {
                val += s[i++];
            }
            --i;
            values.push(stod(val));
        }
        else if (s[i] == ')') {
            // Вычисляем все до открывающей скобки
            while (!ops.empty() && ops.top() != '(') {
                double val2 = values.top(); values.pop();
                double val1 = values.top(); values.pop();
                char op = ops.top(); ops.pop();
                values.push(applyOp(val1, val2, op));
            }
            if (!ops.empty()) ops.pop(); // Удаляем '('
        }
        else {
            // Обработка операторов
            while (!ops.empty() && precedence(ops.top()) >= precedence(s[i])) {
                double val2 = values.top(); values.pop();
                double val1 = values.top(); values.pop();
                char op = ops.top(); ops.pop();
                values.push(applyOp(val1, val2, op));
            }
            ops.push(s[i]);
        }
    }

    // Вычисляем оставшиеся операции
    while (!ops.empty()) {
        double val2 = values.top(); values.pop();
        double val1 = values.top(); values.pop();
        char op = ops.top(); ops.pop();
        values.push(applyOp(val1, val2, op));
    }

    result = values.top();
    return true;
}

// Функция вывода таблицы переменных
void printTable(const map<string, VariableInfo>& variables, const string& currentLine) {
    if (variables.empty()) return;

    cout << "\nAfter processing line: " << currentLine << "\n";
    // Заголовок таблицы
    cout << left << setw(12) << "Variable" << setw(18) << "Type" << setw(8) << "Bytes" << setw(32) << "Range" << "Value\n";
    cout << string(70, '-') << "\n";

    // Вывод данных о переменных
    for (const auto& v : variables) {
        cout << left << setw(12) << v.first << setw(18) << v.second.type
            << setw(8) << v.second.typeInfo.bytes << setw(32) << v.second.typeInfo.range;

        if (!v.second.hasValue) {
            cout << "NULL\n";
        }
        else {
            // Проверяем, является ли тип целочисленным
            string t = v.second.type;
            bool isIntType = t.find("int") != string::npos ||
                t.find("char") != string::npos ||
                t.find("short") != string::npos;

            if (isIntType) {
                cout << (int)(v.second.value) << "\n"; // Вывод как целого
            }
            else {
                cout << fixed << setprecision(6) << v.second.value << "\n"; // Вывод как вещественного
            }
        }
    }
    cout << "\n";
}

int main() {
    ifstream fin("input.txt");
    if (!fin) {
        cerr << "Cannot open input.txt" << endl;
        return 1;
    }

    map<string, VariableInfo> variables; // Хранилище переменных

    string line;
    while (getline(fin, line)) {
        string originalLine = line;
        line = trim(line);
        if (line.empty()) continue;

        // Удаляем точку с запятой в конце
        if (line.back() == ';') line.pop_back();

        vector<string> words = splitWords(line);
        if (words.empty()) continue;

        // Поиск типа в объявлении переменных
        string typeCandidate = "";
        bool typeFound = false;
        TypeInfo typeInfo;

        // Проверяем двухсловные типы (например, "unsigned int")
        if (words.size() >= 2) {
            string twoWords = words[0] + " " + words[1];
            if (typeTable.find(twoWords) != typeTable.end()) {
                typeCandidate = twoWords;
                typeInfo = typeTable[twoWords];
                typeFound = true;
            }
        }

        // Проверяем однсловные типы
        if (!typeFound) {
            if (typeTable.find(words[0]) != typeTable.end()) {
                typeCandidate = words[0];
                typeInfo = typeTable[words[0]];
                typeFound = true;
            }
        }

        // Обработка объявления переменных
        if (typeFound) {
            size_t pos = line.find(typeCandidate);
            if (pos == string::npos) continue;
            string varsPart = line.substr(pos + typeCandidate.length());
            varsPart = trim(varsPart);

            // Разбиваем список переменных
            vector<string> vars = splitByComma(varsPart);

            for (string& var : vars) {
                size_t eqPos = var.find('=');
                if (eqPos != string::npos) {
                    // Переменная с инициализацией
                    string name = trim(var.substr(0, eqPos));
                    string valStr = trim(var.substr(eqPos + 1));
                    try {
                        double val = stod(valStr);
                        variables[name] = { typeCandidate, typeInfo, true, val };
                    }
                    catch (...) {
                        // Если не удалось преобразовать значение
                        variables[name] = { typeCandidate, typeInfo, false, 0.0 };
                    }
                }
                else {
                    // Переменная без инициализации
                    string name = trim(var);
                    variables[name] = { typeCandidate, typeInfo, false, 0.0 };
                }
            }
            printTable(variables, originalLine);
            continue;
        }

        // Обработка присваивания
        size_t eqPos = line.find('=');
        if (eqPos != string::npos) {
            string varName = trim(line.substr(0, eqPos));
            string expr = trim(line.substr(eqPos + 1));

            if (variables.find(varName) != variables.end()) {
                double result;
                if (evaluateExpression(expr, variables, result)) {
                    // Успешно вычислили выражение
                    variables[varName].value = result;
                    variables[varName].hasValue = true;
                }
                else {
                    // Не удалось вычислить (использована неинициализированная переменная)
                    variables[varName].hasValue = false;
                }
                printTable(variables, originalLine);
            }
        }
    }

    fin.close();
    cout << "Analysis completed.\n";
    return 0;
}