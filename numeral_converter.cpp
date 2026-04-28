/*
 * Лабораторная работа №1, Вариант 7
 * Конвертер систем счисления.
 * Перевод из десятичной в двоичную, восьмеричную, шестнадцатеричную и обратно.
 * Кроссплатформенная реализация на C++ (стандарт C++11).
 */

#include <iostream>
#include <string>
#include <sstream>
#include <algorithm>
#include <iomanip>

// Перевод целого десятичного в строку двоичного представления
std::string decToBin(int n) {
    if (n == 0) return "0";
    std::string bin;
    while (n > 0) {
        bin += (n % 2 == 0 ? '0' : '1');
        n /= 2;
    }
    std::reverse(bin.begin(), bin.end());
    return bin;
}

// Перевод целого десятичного в строку восьмеричного представления
std::string decToOct(int n) {
    if (n == 0) return "0";
    std::string oct;
    while (n > 0) {
        oct += ('0' + n % 8);
        n /= 8;
    }
    std::reverse(oct.begin(), oct.end());
    return oct;
}

// Перевод целого десятичного в строку шестнадцатеричного представления
std::string decToHex(int n) {
    if (n == 0) return "0";
    std::string hex;
    const char digits[] = "0123456789ABCDEF";
    while (n > 0) {
        hex += digits[n % 16];
        n /= 16;
    }
    std::reverse(hex.begin(), hex.end());
    return hex;
}

// Перевод из двоичной строки в десятичное число
int binToDec(const std::string& s) {
    int res = 0;
    for (char c : s) {
        if (c != '0' && c != '1') throw std::invalid_argument("Not a binary number");
        res = res * 2 + (c - '0');
    }
    return res;
}

// Перевод из восьмеричной строки в десятичное число
int octToDec(const std::string& s) {
    int res = 0;
    for (char c : s) {
        if (c < '0' || c > '7') throw std::invalid_argument("Not an octal number");
        res = res * 8 + (c - '0');
    }
    return res;
}

// Перевод из шестнадцатеричной строки в десятичное число
int hexToDec(const std::string& s) {
    int res = 0;
    for (char c : s) {
        int digit = -1;
        if (c >= '0' && c <= '9') digit = c - '0';
        else if (c >= 'A' && c <= 'F') digit = c - 'A' + 10;
        else if (c >= 'a' && c <= 'f') digit = c - 'a' + 10;
        else throw std::invalid_argument("Not a hexadecimal number");
        res = res * 16 + digit;
    }
    return res;
}

int main() {
    std::cout << "=== Конвертер систем счисления (Вариант 7) ===" << std::endl;
    std::cout << "1. Из десятичной в двоичную, восьмеричную, шестнадцатеричную" << std::endl;
    std::cout << "2. Из двоичной / восьмеричной / шестнадцатеричной в десятичную" << std::endl;
    std::cout << "Выберите направление (1 или 2): ";

    int choice;
    std::cin >> choice;
    std::cin.ignore();  // убираем '\n' после числа

    if (choice == 1) {
        std::cout << "Введите целое десятичное число: ";
        int num;
        if (!(std::cin >> num)) {
            std::cerr << "Ошибка: введите целое число." << std::endl;
            return 1;
        }
        std::cout << "\n--- Результат ---" << std::endl;
        std::cout << "Десятичное:          " << num << std::endl;
        std::cout << "Двоичное:            " << decToBin(num) << std::endl;
        std::cout << "Восьмеричное:        " << decToOct(num) << std::endl;
        std::cout << "Шестнадцатеричное:   " << decToHex(num) << std::endl;
    }
    else if (choice == 2) {
        std::cout << "Выберите исходную систему счисления:" << std::endl;
        std::cout << "b - двоичная" << std::endl;
        std::cout << "o - восьмеричная" << std::endl;
        std::cout << "h - шестнадцатеричная" << std::endl;
        std::cout << "Ваш выбор: ";
        char base;
        std::cin >> base;
        std::cin.ignore();

        std::cout << "Введите число в выбранной системе: ";
        std::string value;
        std::getline(std::cin, value);

        try {
            int dec = 0;
            if (base == 'b' || base == 'B') {
                dec = binToDec(value);
                std::cout << "Двоичное " << value << " -> десятичное " << dec << std::endl;
            }
            else if (base == 'o' || base == 'O') {
                dec = octToDec(value);
                std::cout << "Восьмеричное " << value << " -> десятичное " << dec << std::endl;
            }
            else if (base == 'h' || base == 'H') {
                dec = hexToDec(value);
                std::cout << "Шестнадцатеричное " << value << " -> десятичное " << dec << std::endl;
            }
            else {
                std::cerr << "Неверный выбор системы счисления." << std::endl;
                return 1;
            }
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << std::endl;
            return 1;
        }
    }
    else {
        std::cerr << "Неверный выбор действия." << std::endl;
        return 1;
    }

    return 0;
}