#define NOMINMAX
#include <iostream>
#include <Windows.h>
#include <limits>

// Прототип функции
// int* ptr — это указатель на целое число (принимает адрес переменной)
void zeroIfNegative(int* ptr);

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    int number;
    std::cout << "Введите целое число: ";
    while (!(std::cin >> number)) {
        std::cout << "Ошибка! Введите целое число: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cout << "До вызова функции: number = " << number << "\n";

    // Вызов функции
    // Передаем адрес переменной с помощью оператора &
    zeroIfNegative(&number);
    std::cout << "После вызова функции: number = " << number << "\n";
    return 0;
}

// Определение функции
void zeroIfNegative(int* ptr) {
    // ptr == nullptr означает, что нам передали "пустой" указатель
    if (ptr == nullptr) {
        return; // Защита от "падения" программы
    }
    
    // *ptr — это разыменование. Мы обращаемся к значению, которое лежит по адресу ptr
    if (*ptr < 0) {
        *ptr = 0; // Меняем значение прямо в памяти по адресу
    }
}