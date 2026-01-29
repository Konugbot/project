#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stack>
#include <algorithm>
#include <unordered_set>
#include <unordered_map>
#include <sstream>
#include <regex>
#include <windows.h>

using namespace std;

void setRussianLocale() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
}
//узел
struct Node { //хранит:
    string line;
    int lineNumber;
    Node* next;
    Node(string l, int n) : line(l), lineNumber(n), next(nullptr) {} //сохраняет строку, номер; изнач некст уз не задан
};

struct STR { 
    Node* first; //ук пер
    int N; //колво узл
    STR() : first(nullptr), N(0) {} //Инициализирует first как nullptr (пуст спис);Уст N = 0 (нет элементов)
};

class SyntaxAnalyzer {
private:
    //хранилища
    STR codeList; //хранит исходный код
    vector<pair<int, string>> errors; //колекция найденных ошибок 1 - номер стрк 2 - описание ошиб
    vector<string> modifiedLines; // содержит исправленные строки
    //система отслеживания переменных
    unordered_set<string> declaredVars; //перем
    unordered_set<string> declaredPointers; //указ
    unordered_set<string> declaredArrays;
    unordered_set<string> declaredFunctions;
    //отслеживание использованния переменных
    unordered_set<string> usedVars;// хранит и позволяет находить неисполз перем
    unordered_set<string> keywords = { "if", "else", "while", "for", "do", "switch",
                                     "case", "default", "return", "break", "continue",
                                     "int", "float", "double", "char", "void", "bool", "string" };
    bool inSwitch = false; //флаг нахождения внутри Switch
    stack<char> bracketStack; //стек скобок

public:
    void readFile(const string& filename) {
        ifstream file(filename); //Создается объект ifstream для чтения файла
        if (!file.is_open()) {
            cerr << "Не удалось открыть файл: " << filename << endl;
            return;
        }

        //Чтение файла построчно
        string line;
        int lineNumber = 1;
        Node* last = nullptr;

        while (getline(file, line)) { //читает до конца
            Node* newNode = new Node(line, lineNumber++); //создание узла с новой строкой
            if (!codeList.first) { //если список пуст
                codeList.first = newNode; //узел становится первым
                last = newNode;
            }
            else {
                last->next = newNode;
                last = last->next; // Обновляем указатель на последний элемент
            }
            codeList.N++; //обнов счетчика строк
        }
        file.close();
    }

    //ядро класса. Выполняет синтаксический анализ кода
    void analyze() {
        Node* current = codeList.first; // current указывает на первый узел списка (codeList.first
        while (current) { //пока не nullptr
            //обработка стр
            string cleanedLine = removeComments(current->line);
            string trimmedLine = trim(cleanedLine);//обрезка пробелов по краям

            //Проверка объявлений переменных:
            checkSingleVariableDeclaration(trimmedLine, current->lineNumber); // пров одиночных объяв
            checkVariableDeclaration(trimmedLine, current->lineNumber); //обнаружение объявлений переменных
            //проверка типов
            checkVariableTypeMismatch(trimmedLine, current->lineNumber);
            //проверка использования
            checkVariableUsage(trimmedLine, current->lineNumber);
            //синтаксические проверки
            checkSemicolon(trimmedLine, current->lineNumber); // пров ";"
            checkCaseAndBreak(trimmedLine, current->lineNumber); //(имя)
            checkArrays(trimmedLine, current->lineNumber);
            //контроль структурных эл
            checkDoWhileBalance(trimmedLine, current->lineNumber);
            checkLoopBrackets(trimmedLine, current->lineNumber); //проверка скобок циклов
            checkBracketsLocally(trimmedLine);// локальная проверка скобок

            modifiedLines.push_back(current->line); //сохран модиф стр
            current = current->next;
        }
        //глобальные проверки после обхода
        checkBracketsGlobally(); //скобок
        checkUnusedVariables(); //неиспольз перемен
    }

    //удал
    string removeComments(const string& line) { // стр ремов....(принимает конст ссылк на исх стр)
        string result = line; //созд копии
        //однострочные
        //find возвр size_t - позицию строки
        size_t singleLinePos = result.find("//"); //ищем "//"
        if (singleLinePos != string::npos) { //Если позиция "//" не равна "не найдено"
            result = result.substr(0, singleLinePos); //создает подстроку от начала до позиции перед "//"
        }

        //многострочные
        size_t multiLineStart = result.find("/*");
        //Проверка наличия начала
        if (multiLineStart != string::npos) {
            size_t multiLineEnd = result.find("*/");
            //обработка 2 сцен
            //полный комментарий "/* ... */"
            if (multiLineEnd != string::npos) {
                result = result.substr(0, multiLineStart) + result.substr(multiLineEnd + 2);
            }
            // "/*         ...          "
            else {
                result = result.substr(0, multiLineStart);
            }
        }

        return result;
    }

    //Проверка одиночных объявлений переменных
    void checkSingleVariableDeclaration(const string& line, int lineNumber) {
        if (line.empty()) return; //Пропуск пустых

        bool isDeclaration = false; //, является ли текущая строка объявлением переменной
        //Проверяет, начинается ли строка с ключевого слова
        vector<string> types = { "int", "float", "double", "char", "bool", "void", "short", "long", "string" };
        //цикл по выше
        for (const auto& type : types) { //фор (авт определ типа с конст ссылк
            if (line.find(type) == 0) { //проверка начала
                isDeclaration = true;
                break;
            }
        }

        //выполняет проверку на множественные объявления переменных в одной строке
        if (isDeclaration) { // если isDeclaration установлен в true
            //подсчет запятых
            int commaCount = count(line.begin(), line.end(), ','); //диапазон от начала до конца
            if (commaCount > 0) {
                errors.emplace_back(lineNumber, "Несколько объявлений в одной строке");
            }
        }
    }

    //проверка объявлений переменных
    void checkVariableDeclaration(const string& line, int lineNumber) {
        if (line.empty()) return; //если строка пуста - выходим

        // (Р"((перечисление типов) \s+ - один или более пробел (имена перемен. начинаться а)с буквы или подчеркивания б)Может содержать буквы, цифры и подчеркивания в)Группа захвата 2(сохраняет имя переменной))
        // '\s*(?:=\s*[^;]+)?' - \s * -ноль или более пробелов, (? : ...) - незахватывающая группа - знак равенства и всё до точки с запятой
        regex varDecl(R"((int|float|double|char|bool|void|short|long|string)\s+([a-zA-Z_][a-zA-Z0-9_]*)\s*(?:=\s*[^;]+)?\s*;)");
        smatch match;
        if (regex_search(line, match, varDecl)) { //первое совпадение в строке, сохранениие в match
            string varName = match[2]; // обращение ко второй группе захвата (имени перем)
            declaredVars.insert(varName); //добавление в unordered_set
        }

        //ук
        regex ptrDecl(R"((int|float|double|char|bool|void|short|long)\s*\*\s*([a-zA-Z_][a-zA-Z0-9_]*)\s*;)");
        if (regex_search(line, match, ptrDecl)) {
            string ptrName = match[2];
            declaredPointers.insert(ptrName);
        }

        //мас
        regex arrDecl(R"((int|float|double|char|bool|void|short|long|string)\s+([a-zA-Z_][a-zA-Z0-9_]*)\s*\[\s*\d+\s*\]\s*;)");
        if (regex_search(line, match, arrDecl)) {
            string arrName = match[2];
            declaredArrays.insert(arrName);
        }

        //функ
        regex funcDecl(R"((int|float|double|char|bool|void|short|long|string)\s+([a-zA-Z_][a-zA-Z0-9_]*)\s*\([^)]*\)\s*(?:;|\{))");
        if (regex_search(line, match, funcDecl)) {
            string funcName = match[2];
            declaredFunctions.insert(funcName);

            string params = match[0]; //полный текст объяв функции
            //поиск скобок параметров
            size_t openParen = params.find('(');
            size_t closeParen = params.find(')');
            //проверим есть ли в строке ("" и ")"
            if (openParen != string::npos && closeParen != string::npos) {
                //извлекает список параметров функции из полного объявления, вырезая подстроку между круглыми скобками
                string paramList = params.substr(openParen + 1, closeParen - openParen - 1);
                istringstream iss(paramList); //Создание потока для разбора
                string param; //Объявление переменной для параметра
                while (getline(iss, param, ',')) { //Разбивает paramList на отдельные параметры по запятым
                    param = trim(param); //удаляешь пробелы в начале и конце параметра
                    //Поиск последнего пробела. rfind: Поиск справа налево (чтобы найти последний пробел)
                    size_t lastSpace = param.rfind(' '); //Находит разделение между типом и именем параметра
                    if (lastSpace != string::npos) { // проверяет, был ли найден пробел в строке параметра
                        string paramName = param.substr(lastSpace + 1); // извлечение имени параметра
                        declaredVars.insert(paramName); //сохранение имени параметра
                    }
                }
            }
        }
    }

    //проверяет соответствие типа переменной и присваиваемого значения
    void checkVariableTypeMismatch(const string& line, int lineNumber) {
        if (line.empty()) return;

        //(int) - тип переменной (целочисленный) "\s +" -один или более пробелов
        // "([a - zA - Z_][a - zA - Z0 - 9_] *)" - имя переменной(начинается с буквы или подчёркивания, может содержать буквы, цифры и подчёркивания)
        // "\s *= \s *" -знак равенства с возможными пробелами вокруг
        // "([^; ] + )" - значение инициализации(всё до точки с запятой)
        // "\s*;" -точка с запятой с возможными пробелами перед ней
        regex intDecl(R"((int)\s+([a-zA-Z_][a-zA-Z0-9_]*)\s*=\s*([^;]+)\s*;)");
        regex floatDecl(R"((float|double)\s+([a-zA-Z_][a-zA-Z0-9_]*)\s*=\s*([^;]+)\s*;)");
        regex charDecl(R"((char)\s+([a-zA-Z_][a-zA-Z0-9_]*)\s*=\s*([^;]+)\s*;)");
        regex boolDecl(R"((bool)\s+([a-zA-Z_][a-zA-Z0-9_]*)\s*=\s*([^;]+)\s*;)");
        regex stringDecl(R"((string)\s+([a-zA-Z_][a-zA-Z0-9_]*)\s*=\s*([^;]+)\s*;)");

        smatch match; //хранит результаты поиска регулярного выражения в строке

        //Поиск совпадений с шаблонами
        if (regex_search(line, match, intDecl)) { //Если найдено совпадение с intDecl, из match извлекаются:
            string varType = match[1]; // тип переменной
            string varName = match[2]; //имя
            string value = trim(match[3]); //значение( с удалением пробелов вокруг значения)

            if (!isInteger(value) && !isIntegerWithSuffix(value)) { //если не является целым числом (второе для сс 10+)
                errors.emplace_back(lineNumber, "Несоответствие типа: " + varType + " " + varName +
                    " инициализируется значением '" + value + "'");
            }
        }
        else if (regex_search(line, match, floatDecl)) {
            string varType = match[1];
            string varName = match[2];
            string value = trim(match[3]);

            if (!isFloatingPoint(value) && !isInteger(value)) {
                errors.emplace_back(lineNumber, "Несоответствие типа: " + varType + " " + varName +
                    " инициализируется значением '" + value + "'");
            }
        }
        else if (regex_search(line, match, charDecl)) {
            string varType = match[1];
            string varName = match[2];
            string value = trim(match[3]);

            if (!isCharLiteral(value)) {
                errors.emplace_back(lineNumber, "Несоответствие типа: " + varType + " " + varName +
                    " инициализируется значением '" + value + "'");
            }
        }
        else if (regex_search(line, match, boolDecl)) {
            string varType = match[1];
            string varName = match[2];
            string value = trim(match[3]);

            if (!isBoolLiteral(value)) {
                errors.emplace_back(lineNumber, "Несоответствие типа: " + varType + " " + varName +
                    " инициализируется значением '" + value + "'");
            }
        }
        else if (regex_search(line, match, stringDecl)) {
            string varType = match[1];
            string varName = match[2];
            string value = trim(match[3]);

            if (!isStringLiteral(value)) {
                errors.emplace_back(lineNumber, "Несоответствие типа: " + varType + " " + varName +
                    " инициализируется значением '" + value + "'");
            }
        }
    }

    //проверку использования переменных в строке кода, чтобы обнаружить: а) Необъявленные переменные(ошибка). б) Учет использованных переменных
    void checkVariableUsage(const string& line, int lineNumber) {
        // Если строка пустая, выходим из функции
        if (line.empty()) return;

        // Создаем поток для чтения строки (разбивает строку на токены по пробелам)
        istringstream iss(line);
        // Переменная для хранения текущего токена (слова)
        string token;

        // Читаем токены из строки
        while (iss >> token) {
            // Пропускаем вызовы функций
            if (token.find('(') != string::npos) {
                continue;
            }

            //не-буквенно-цифровые символы (кроме подчеркивания)
            token = removeNonAlphaNum(token);

            // Пропускаем ключевые слова (if, else, while и т.д.)
            if (keywords.find(token) != keywords.end()) continue;
            // Пропускаем числовые литералы (состоящие только из цифр)
            if (all_of(token.begin(), token.end(), ::isdigit)) continue;

            // Проверяем, начинается ли токен с буквы (потенциальное имя переменной)
            if (isalpha(token[0])) {
                // Проверяем, не объявлена ли переменная ни в одном из контейнеров:
            
                if (declaredVars.find(token) == declaredVars.end() &&
                    declaredPointers.find(token) == declaredPointers.end() &&
                    declaredArrays.find(token) == declaredArrays.end() &&
                    declaredFunctions.find(token) == declaredFunctions.end()) {
                    errors.emplace_back(lineNumber, "Использование необъявленной переменной: " + token);
                }
                else {
                    // Если переменная объявлена - добавляем ее
                    usedVars.insert(token);
                }
            }
        }
    }

    //проверяет, должна ли строка кода заканчиваться ;
    void checkSemicolon(const string& line, int lineNumber) {
        if (line.empty()) return; //функц завершается
        if (line.find('{') != string::npos) return;
        if (line.find('}') != string::npos) return;
        if (line[0] == '#') return;
        if (line.find("case") == 0) return;
        //если содержит
        if (line.find('(') != string::npos && line.find(')') != string::npos) {
            if (line.find('{') != string::npos || line.back() == ')') return;
        }

        if (line.back() != ';') { //если не заканчивается
            errors.emplace_back(lineNumber, "Отсутствует точка с запятой");
        }
    }
    //case должен внутри switch; break должен внутри switch или цикла
    void checkCaseAndBreak(const string& line, int lineNumber) {
        if (line.find("switch") != string::npos) {
            inSwitch = true; //флаг
        }
        //конец switch ("}") и если активен флаг
        if (line.find('}') != string::npos && inSwitch) {
            inSwitch = false;
        }

        if (!inSwitch) {// если флаг -
            if (line.find("case") != string::npos) {
                errors.emplace_back(lineNumber, "case вне switch");
            }
            if (line.find("break") != string::npos) {
                errors.emplace_back(lineNumber, "break вне switch");
            }
        }
    }

    void checkArrays(const string& line, int lineNumber) {
        //[][]* - имя массива "\[" - открывающая квадратная скобка "\s *" -возможные пробелы "\w +" -индекс(буквы, цифры, подчёркивания) "\s *" -возможные пробелы "\]" - закрывающая квадратная скобка
        regex arrAccess(R"([a-zA-Z_][a-zA-Z0-9_]*\[\s*\w+\s*\])");
        smatch match;
        string::const_iterator searchStart(line.cbegin()); //итератор (зел) его возвращает на начало строки line 
        //цикл поиска всех обращений к массивам
        //Ищет в строке line совпадения с регулярным выражением arrAccess
        //line.cend() — конец строки (граница поиска). match — объект smatch, куда сохраняются результаты поиска.
        //аrrAccess — регулярное выражение для поиска обращений к массивам
        while (regex_search(searchStart, line.cend(), match, arrAccess)) { 
            // = найденная подстрока, ищет поз символа [ в подстроке, извлекает часть до [ (имя)
            string arrName = match.str().substr(0, match.str().find('['));
            if (declaredArrays.find(arrName) == declaredArrays.end()) {
                errors.emplace_back(lineNumber, "Использование необъявленного массива: " + arrName);
            }
            //перемещение итератора для продолжения поиска
            searchStart = match[0].second;
            //match[0] — ссылка на полное совпадение с регулярным выражением.
            //second — итератор, указывающий на символ после найденного совпадения.
        }
    }

    void checkDoWhileBalance(const string& line, int lineNumber) {
        static stack<int> doStack; //стек сохраняется между вызовами, хранит номера срок где встречается do для каждого while
        if (line.find("do") != string::npos && line.find('{') != string::npos) {
            doStack.push(lineNumber); // помещается номер стр
        }
        if (line.find("while") != string::npos && line.find(';') != string::npos) {
            if (doStack.empty()) {
                errors.emplace_back(lineNumber, "while без соответствующего do");
            }
            else { //если стек не пуст, извлекаем верхний эл, соответ do
                doStack.pop();
            }
        }
    }

    //проверка {
    void checkLoopBrackets(const string& line, int lineNumber) {
        if (line.find("for") != string::npos || line.find("while") != string::npos || line.find("do") != string::npos) {
            if (line.find('{') == string::npos) {
                errors.emplace_back(lineNumber, "Отсутствует открывающая фигурная скобка у цикла");
            }
        }
    }

    //локальная проверка локальных скобок
    void checkBracketsLocally(const string& line) {
        for (char c : line) {
            if (c == '(' || c == '[' || c == '{') { //открыт
                bracketStack.push(c);
            }
            else if (c == ')' || c == ']' || c == '}') { //закрыт
                if (bracketStack.empty()) continue; //если стек не пуст - иначе скобка лишняя
                char top = bracketStack.top(); //сравнивается с последней откр скобкой в стеке
                if ((c == ')' && top == '(') ||
                    (c == ']' && top == '[') ||
                    (c == '}' && top == '{')) {
                    bracketStack.pop(); //удаление скобки, если пара валидна, иначе закрытая скобка игнорируется и проверяется в глоб
                }
            }
        }
    }

    //глоб скобки
    void checkBracketsGlobally() {
        // Стек для отслеживания открывающих скобок: хранит (тип скобки, (номер строки, позиция))
        stack<pair<char, pair<int, int>>> bracketStack;
        // Вектор для хранения найденных ошибок: (номер строки, позиция, тип скобки)
        vector<tuple<int, int, char>> bracketErrors;

        // Лямбда-функция для удаления строковых литералов из строки кода
        auto removeStringLiterals = [](const string& line) {
            // Регулярное выражение для поиска строк в кавычках
            regex stringLiteral(R"("[^"]*")");
            // Заменяет все найденные строки на пустые строки
            return regex_replace(line, stringLiteral, "");
            };

        // Лямбда-функция для проверки, находится ли позиция внутри комментария
        auto isInsideComment = [](const string& line, size_t pos) {
            return line.substr(0, pos).find("//") != string::npos;
            };

        // Первый проход: анализ и сбор ошибок
        for (int lineNum = 0; lineNum < modifiedLines.size(); ++lineNum) {
            // Получаем текущую строку кода
            string line = modifiedLines[lineNum];
            // Очищаем строку от комментариев и строковых литералов
            string cleanedLine = removeComments(line);
            cleanedLine = removeStringLiterals(cleanedLine);

            for (size_t pos = 0; pos < cleanedLine.size(); ++pos) {
                char c = cleanedLine[pos];
                if (isInsideComment(cleanedLine, pos)) continue;

                if (c == '(' || c == '[' || c == '{') {
                    bracketStack.push({ c, {lineNum, static_cast<int>(pos)} });
                }
                else if (c == ')' || c == ']' || c == '}') {
                    // Если стек пуст - это лишняя закрывающая скобка
                    if (bracketStack.empty()) {
                        bracketErrors.emplace_back(lineNum, pos, c);
                        continue;
                    }

                    // Получаем ожидаемую скобку из вершины стека
                    char expected = bracketStack.top().first;
                    // Проверяем соответствие
                    bool isMatch =
                        (c == ')' && expected == '(') ||
                        (c == ']' && expected == '[') ||
                        (c == '}' && expected == '{');

                    // Если скобки не соответствуют - добавляем ошибку
                    if (!isMatch) {
                        bracketErrors.emplace_back(lineNum, pos, c);
                    }
                    else {
                        // Если соответствуют - удаляем
                        bracketStack.pop();
                    }
                }
            }
        }

        // Второй проход: исправление ошибок (обратный порядок)
        for (auto it = bracketErrors.rbegin(); it != bracketErrors.rend(); ++it) {
            // Извлекаем информацию об ошибке
            int lineNum = get<0>(*it);
            int pos = get<1>(*it);
            char bracket = get<2>(*it);
            // Получаем ссылку на строку для модификации
            string& line = modifiedLines[lineNum];

            // Находим позицию комментария в строке
            size_t commentPos = line.find("//"); 

            if (bracketStack.empty()) {
                if (commentPos != string::npos && pos > commentPos) {
                    // Если скобка после комментария, удаляем ее
                    line.erase(pos, 1);
                    errors.emplace_back(lineNum + 1, string(1, bracket));
                }
                else {
                    line.erase(pos, 1);
                    errors.emplace_back(lineNum + 1, "Удалена лишняя закрывающая скобка: " + string(1, bracket));
                }
            }
            else {
                char expected = bracketStack.top().first;
                char correct =
                    (expected == '(') ? ')' :
                    (expected == '[') ? ']' : '}';

                if (commentPos != string::npos && pos > commentPos) {
                    // Если нужно исправить скобку после комментария, перемещаем исправление перед комментарием
                    line.insert(commentPos, 1, correct);
                    errors.emplace_back(lineNum + 1,string(1, correct));
                }
                else {
                    line[pos] = correct;
                    errors.emplace_back(lineNum + 1,
                        "Исправлена несоответствующая скобка: " + string(1, bracket) +
                        " на " + string(1, correct));
                }
                bracketStack.pop();
            }
        }

        // Добавление недостающих закрывающих скобок
        while (!bracketStack.empty()) {
            // Берем скобку с вершины стека
            auto top = bracketStack.top();
            bracketStack.pop();

            int lineNum = top.second.first;
            char closing =
                (top.first == '(') ? ')' :
                (top.first == '[') ? ']' : '}';

            string& line = modifiedLines[lineNum];
            size_t commentPos = line.find("//");

            if (commentPos != string::npos) {
                // Вставляем скобку перед комментарием
                line.insert(commentPos, 1, closing);
                errors.emplace_back(lineNum + 1,
                    "Добавлена недостающая закрывающая скобка перед комментарием: " + string(1, closing));
            }
            else {
                // Или в конец строки, если комментария нет
                line += closing;
                errors.emplace_back(lineNum + 1,
                    "Добавлена недостающая закрывающая скобка: " + string(1, closing));
            }
        }
    }

    // Проверка неиспользованных переменных
    void checkUnusedVariables() {
        // Перебираем все объявленные переменные
        for (const auto& var : declaredVars) {
            // Проверяем, что переменная не использовалась
            if (usedVars.find(var) == usedVars.end()) {
                // Ищем строку с объявлением переменной
                int lineNum = findDeclarationLine(var);
                if (lineNum != -1) {
                    // Записываем ошибку о неиспользованной переменной
                    errors.emplace_back(lineNum, "Неиспользованная переменная: " + var);
                }
            }
        }
    }

    // Поиск строки с объявлением переменной
    int findDeclarationLine(const string& varName) {
        Node* current = codeList.first;
        // Перебираем все строки кода
        while (current) {
            // Очищаем строку от комментариев
            string cleanedLine = removeComments(current->line);
            // Если имя переменной найдено в строке
            if (cleanedLine.find(varName) != string::npos) {
                // Проверяем, является ли строка объявлением переменной
                if (regex_search(cleanedLine,
                    regex("(int|float|double|char|bool|void|short|long|string)\\s+" + varName + "\\s*[;=]")) ||
                    regex_search(cleanedLine,
                        regex("(int|float|double|char|bool|void|short|long|string)\\s+" + varName + "\\s*\\["))) {
                    // Возвращаем номер строки с объявлением
                    return current->lineNumber;
                }
            }
            current = current->next;
        }
        // Если объявление не найдено
        return -1;
    }

    void printErrors() {
        // Сортировка ошибок по номеру строки
        sort(errors.begin(), errors.end(),
            [](const pair<int, string>& a, const pair<int, string>& b) {
                return a.first < b.first;
            });
        //вывод каждой ошибки
        for (const auto& error : errors) {
            cout << "Line " << error.first << ": " << error.second << endl;
        }
    }

    //запись модифицированного кода
    void writeOutput(const string& filename) {
        ofstream file(filename);
        if (!file.is_open()) {
            cerr << "Не удалось создать файл: " << filename << endl;
            return;
        }

        //записываем модифицир строки
        for (const auto& line : modifiedLines) {
            file << line << endl;
        }
        file.close();
    }

private:
    // Удаление пробелов в начале и конце строки
    string trim(const string& s) {
        size_t start = s.find_first_not_of(" \t");
        size_t end = s.find_last_not_of(" \t");
        return (start == string::npos) ? "" : s.substr(start, end - start + 1);
    }

    // Удаление всех не-буквенно-цифровых символов (кроме подчеркивания)
    string removeNonAlphaNum(const string& s) {
        string result;
        for (char c : s) {
            if (isalnum(c) || c == '_') {
                result += c;
            }
        }
        return result;
    }

    // Проверка, является ли строка целым числом
    bool isInteger(const string& s) {
        if (s.empty()) return false;
        size_t pos = 0;
        try {
            stoi(s, &pos);
            return pos == s.size();
        }
        catch (...) {
            return false;
        }
    }

    // Проверка целого числа с суффиксом (например, 123L)
    bool isIntegerWithSuffix(const string& s) {
        regex intRegex(R"(^-?\d+[uUlL]{0,2}$)");
        return regex_match(s, intRegex);
    }

    bool isFloatingPoint(const string& s) {
        if (s.empty()) return false;
        size_t pos = 0;
        try {
            stod(s, &pos);
            return pos == s.size();
        }
        catch (...) {
            return false;
        }
    }

    bool isCharLiteral(const string& s) {
        regex charRegex(R"(^'.'$|^'\\[nrt0'"]'$)");
        return regex_match(s, charRegex);
    }

    bool isBoolLiteral(const string& s) {
        return s == "true" || s == "false" || s == "0" || s == "1";
    }

    bool isStringLiteral(const string& s) {
        return s.size() >= 2 && s.front() == '"' && s.back() == '"';
    }
};

int main() {
    setRussianLocale();
    SyntaxAnalyzer analyzer;
    analyzer.readFile("input.txt");
    analyzer.analyze();
    analyzer.printErrors();
    analyzer.writeOutput("output.txt");
    
    std::ifstream file("output.txt");

    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл output.txt" << std::endl;
        return 1;
    }

    std::string line;
    int lineNumber = 1;

    // Читаем файл построчно
    while (std::getline(file, line)) {
        // Выводим номер строки и её содержимое
        std::cout << lineNumber << ": " << line << std::endl;
        lineNumber++;
    }

    file.close();
    return 0;
}