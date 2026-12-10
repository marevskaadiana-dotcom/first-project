#define NOMINMAX
#include <iostream>
#include <Windows.h>
#include <limits>

// Обычные математические функции
double add(double a, double b) { return a + b; }
double subtract(double a, double b) { return a - b; }
double multiply(double a, double b) { return a * b; }
double divide(double a, double b) { 
    if (b == 0) return 0; // Простейшая защита от деления на ноль
    return a / b; 
}

// Задаем сложный тип для указателя на функцию:
// Указатель на функцию, которая принимает два double и возвращает double
typedef double (*MathOperation)(double, double);

// Прототип главной функции (возвращает указатель на функцию)
MathOperation getOperation(char op);

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    char choice;
    double num1, num2;
    std::cout << "Калькулятор (Указатели на функции)\n";
    std::cout << "Выберите операцию (+, -, *, /): ";
    std::cin >> choice;
    // Вызов функции, возвращающей указатель
    MathOperation operation = getOperation(choice);
    if (operation == nullptr) {
        std::cout << "ОШИБКА: Неизвестная операция!\n";
        return 1;
    }

    std::cout << "Введите первое число: ";
    while (!(std::cin >> num1)) {
        std::cout << "ОШИБКА! Введите число: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << "Введите второе число: ";
    while (!(std::cin >> num2)) {
        std::cout << "ОШИБКА! Введите число: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    // Вызов функции через указатель
    // operation(num1, num2) — это то же самое, что и add(num1, num2)
    double result = operation(num1, num2);
    std::cout << "\nРезультат: " << result << "\n";
    return 0;
}

// Реализация функции, возвращающей указатель на функцию
MathOperation getOperation(char op) {
    switch (op) {
        case '+': return add;       // Возвращаем адрес функции add
        case '-': return subtract;  // Возвращаем адрес функции subtract
        case '*': return multiply;  // Возвращаем адрес функции multiply
        case '/': return divide;    // Возвращаем адрес функции divide
        default:  return nullptr;   // Если символ непонятный, возвращаем пустой указатель
    }
}