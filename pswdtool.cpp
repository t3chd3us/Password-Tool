#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <windows.h>

using namespace std;

// Назви файлів, з якими працює програма
const string TOP_FILE = "top100.txt";
const string GENERATED_FILE = "generated.txt";

// Таблиця символів для кодування Base64
const string BASE64_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

// Виводить підказку і зчитує рядок з клавіатури
string readLine(const string& prompt) {
    cout << prompt;
    string text;
    getline(cin, text);
    return text;
}

// Базовий клас правила перевірки пароля (абстрактний, від нього наслідуються всі правила)
class Rule {
public:
    virtual ~Rule() {}
    // Чи виконує пароль це правило
    virtual bool check(const string& password) const = 0;
    // Текст, який показується, якщо правило не виконано
    virtual string description() const = 0;
};

// Правило: довжина не менше 8 символів
class LengthRule : public Rule {
public:
    bool check(const string& password) const override {
        return password.size() >= 8;
    }
    string description() const override {
        return "менше 8 символів";
    }
};

// Правило: є хоча б одна строчна буква
class LowerRule : public Rule {
public:
    bool check(const string& password) const override {
        for (size_t i = 0; i < password.size(); i++) {
            if (password[i] >= 'a' && password[i] <= 'z') {
                return true;
            }
        }
        return false;
    }
    string description() const override {
        return "немає строчних букв";
    }
};

// Правило: є хоча б одна заглавна буква
class UpperRule : public Rule {
public:
    bool check(const string& password) const override {
        for (size_t i = 0; i < password.size(); i++) {
            if (password[i] >= 'A' && password[i] <= 'Z') {
                return true;
            }
        }
        return false;
    }
    string description() const override {
        return "немає заглавних букв";
    }
};

// Правило: є хоча б одна цифра
class DigitRule : public Rule {
public:
    bool check(const string& password) const override {
        for (size_t i = 0; i < password.size(); i++) {
            if (password[i] >= '0' && password[i] <= '9') {
                return true;
            }
        }
        return false;
    }
    string description() const override {
        return "немає цифр";
    }
};

// Правило: є хоча б один спецсимвол (не літера і не цифра)
class SymbolRule : public Rule {
public:
    bool check(const string& password) const override {
        for (size_t i = 0; i < password.size(); i++) {
            char c = password[i];
            bool isLetter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
            bool isDigit = (c >= '0' && c <= '9');
            if (!isLetter && !isDigit) {
                return true;
            }
        }
        return false;
    }
    string description() const override {
        return "немає спецсимволів";
    }
};

// Перевіряє пароль, зберігаючи список усіх правил (поліморфізм через вказівники на Rule)
class PasswordChecker {
private:
    vector<Rule*> rules;

public:
    // Створює всі правила; кожне правило — об'єкт свого класу-наследника
    PasswordChecker() {
        rules.push_back(new LengthRule());
        rules.push_back(new LowerRule());
        rules.push_back(new UpperRule());
        rules.push_back(new DigitRule());
        rules.push_back(new SymbolRule());
    }

    // Звільняє пам'ять, виділену під правила
    ~PasswordChecker() {
        for (size_t i = 0; i < rules.size(); i++) {
            delete rules[i];
        }
    }

    // Повертає кількість виконаних правил і заповнює список зауважень
    int check(const string& password, vector<string>& problems) const {
        int score = 0;
        for (size_t i = 0; i < rules.size(); i++) {
            if (rules[i]->check(password)) {
                score++;
            }
            else {
                problems.push_back(rules[i]->description());
            }
        }
        return score;
    }

    // Загальна кількість правил
    int totalRules() const {
        return (int)rules.size();
    }

    // Перетворює кількість виконаних правил на текстову оцінку
    string strengthName(int score) const {
        if (score == totalRules()) {
            return "сильний";
        }
        if (score >= 3) {
            return "середній";
        }
        return "слабкий";
    }
};

// Працює зі списком найпопулярніших паролів з файлу
class CommonPasswords {
private:
    string fileName;

public:
    CommonPasswords(const string& name) : fileName(name) {}

    // Перевіряє, чи є пароль у файлі
    bool contains(const string& password) const {
        ifstream in(fileName.c_str());
        if (!in) {
            cout << "Файл " << fileName << " не знайдено, перевірка по списку пропущена" << endl;
            return false;
        }
        string line;
        while (getline(in, line)) {
            if (line == password) {
                return true;
            }
        }
        return false;
    }
};

// Кодування і декодування Base64 (статичні функції, створювати об'єкт не потрібно)
class Base64 {
public:
    // Кодує рядок: кожні 3 байти перетворюються на 4 символи
    static string encode(const string& input) {
        string result;
        size_t i = 0;
        while (i < input.size()) {
            unsigned int b0 = (unsigned char)input[i];
            unsigned int b1 = 0;
            unsigned int b2 = 0;
            if (i + 1 < input.size()) {
                b1 = (unsigned char)input[i + 1];
            }
            if (i + 2 < input.size()) {
                b2 = (unsigned char)input[i + 2];
            }
            unsigned int triple = (b0 << 16) | (b1 << 8) | b2;

            result += BASE64_CHARS[(triple >> 18) & 63];
            result += BASE64_CHARS[(triple >> 12) & 63];
            if (i + 1 < input.size()) {
                result += BASE64_CHARS[(triple >> 6) & 63];
            }
            else {
                result += '=';
            }
            if (i + 2 < input.size()) {
                result += BASE64_CHARS[triple & 63];
            }
            else {
                result += '=';
            }
            i += 3;
        }
        return result;
    }

    // Декодує рядок з Base64 назад у текст
    static string decode(const string& input) {
        string result;
        unsigned int buffer = 0;
        int bits = 0;
        for (size_t i = 0; i < input.size(); i++) {
            if (input[i] == '=') {
                break;
            }
            size_t value = BASE64_CHARS.find(input[i]);
            if (value == string::npos) {
                continue;
            }
            buffer = ((buffer << 6) | (unsigned int)value) & 0xFFFFFF;
            bits += 6;
            if (bits >= 8) {
                bits -= 8;
                result += (char)((buffer >> bits) & 0xFF);
            }
        }
        return result;
    }
};

// Генерує випадкові паролі, у яких є всі типи символів
class PasswordGenerator {
public:
    // Створює пароль заданої довжини
    string generate(int length) const {
        string lower = "abcdefghijklmnopqrstuvwxyz";
        string upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        string digits = "0123456789";
        string symbols = "!@#$%^&*()-_=+";
        string all = lower + upper + digits + symbols;

        string password;
        password += lower[rand() % lower.size()];
        password += upper[rand() % upper.size()];
        password += digits[rand() % digits.size()];
        password += symbols[rand() % symbols.size()];

        while ((int)password.size() < length) {
            password += all[rand() % all.size()];
        }

        // Перемішуємо символи, щоб обов'язкові стояли не на початку
        for (int i = (int)password.size() - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            char temp = password[i];
            password[i] = password[j];
            password[j] = temp;
        }
        return password;
    }
};

// Зберігає закодовані паролі у файл і читає їх звідти
class PasswordStorage {
private:
    string fileName;

public:
    PasswordStorage(const string& name) : fileName(name) {}

    // Дописує пароль у файл у закодованому вигляді
    void save(const string& password) const {
        ofstream out(fileName.c_str(), ios::app);
        out << Base64::encode(password) << endl;
    }

    // Виводить усі збережені паролі, декодуючи їх
    void showAll() const {
        ifstream in(fileName.c_str());
        if (!in) {
            cout << "Файл з паролями ще не створено" << endl;
            return;
        }
        string line;
        int number = 1;
        while (getline(in, line)) {
            if (line.empty()) {
                continue;
            }
            cout << number << ". " << Base64::decode(line) << endl;
            number++;
        }
        if (number == 1) {
            cout << "Збережених паролів немає" << endl;
        }
    }
};

// Головний клас програми: з'єднує всі частини і керує меню
class PasswordTool {
private:
    PasswordChecker checker;
    CommonPasswords common;
    PasswordGenerator generator;
    PasswordStorage storage;

    // Пункт меню: перевірка введеного пароля
    void checkPassword() const {
        string password = readLine("Введіть пароль: ");

        vector<string> problems;
        int score = checker.check(password, problems);

        cout << "Оцінка пароля: " << checker.strengthName(score) << endl;
        if (!problems.empty()) {
            cout << "Чого не вистачає:" << endl;
            for (size_t i = 0; i < problems.size(); i++) {
                cout << "  - " << problems[i] << endl;
            }
        }
        if (common.contains(password)) {
            cout << "Увага: цей пароль є у списку 100 найпопулярніших!" << endl;
        }
        else {
            cout << "Пароля немає у списку 100 найпопулярніших" << endl;
        }
    }

    // Пункт меню: генерація, збереження і показ пароля
    void generateAndSave() const {
        string text = readLine("Довжина пароля (від 8 до 32): ");
        int length = atoi(text.c_str());
        if (length < 8) {
            length = 8;
        }
        if (length > 32) {
            length = 32;
        }

        string password = generator.generate(length);
        storage.save(password);

        cout << "Згенерований пароль: " << password << endl;
        cout << "Закодований пароль збережено у файл " << GENERATED_FILE << endl;

        vector<string> problems;
        int score = checker.check(password, problems);
        cout << "Оцінка пароля: " << checker.strengthName(score) << endl;
    }

public:
    PasswordTool() : common(TOP_FILE), storage(GENERATED_FILE) {}

    // Запускає меню і працює, поки користувач не вибере вихід
    void run() const {
        while (true) {
            cout << endl;
            cout << "1 - Перевірити пароль" << endl;
            cout << "2 - Згенерувати пароль" << endl;
            cout << "3 - Показати збережені паролі" << endl;
            cout << "0 - Вихід" << endl;

            string text = readLine("Ваш вибір: ");
            int choice = atoi(text.c_str());

            if (choice == 0) {
                break;
            }
            else if (choice == 1) {
                checkPassword();
            }
            else if (choice == 2) {
                generateAndSave();
            }
            else if (choice == 3) {
                storage.showAll();
            }
            else {
                cout << "Немає такого пункту меню" << endl;
            }
        }
    }
};

// Головна функція: налаштування консолі, генератор випадкових чисел і запуск програми
int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    srand((unsigned int)time(0));

    PasswordTool tool;
    tool.run();
    return 0;
}
