#define NOMINMAX
#include <iostream>
#include <Windows.h>
#include <cstdlib>
#include <ctime>

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    int size;
    std::cout << "Введите размер массива: ";
    std::cin >> size;
    if (size <= 0) {
        std::cout << "ОШИБКА: Размер должен быть больше нуля!\n";
        return 1;
    }

    // Создание динамического массива
    int* arr = new int[size];
    // Инициализация генератора
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    // Заполнение массива случайными числами от 1 до 9
    std::cout << "Сгенерированный массив: ";
    for (int i = 0; i < size; i++) {
        arr[i] = std::rand() % 9 + 1; 
        std::cout << arr[i] << " ";
    }
    std::cout << "\n";

    // Создание реверсированной копии (для сравнения)
    int* reversedArr = new int[size];
    for (int i = 0; i < size; i++) {
        // Берем элементы с конца оригинального массива
        reversedArr[i] = arr[size - 1 - i];
    }
    // Вывод реверсированного массива (для наглядности)
    std::cout << "Реверсированный массив:  ";
    for (int i = 0; i < size; i++) {
        std::cout << reversedArr[i] << " ";
    }
    std::cout << "\n\n";

    // Сравнение массивов
    bool isPalindrome = true;
    for (int i = 0; i < size; i++) {
        if (arr[i] != reversedArr[i]) {
            isPalindrome = false;
            break; // Если нашли хотя бы одно несовпадение, дальше можно не проверять
        }
    }

    // Вывод результата
    if (isPalindrome) {
        std::cout << "Результат: Массив ЯВЛЯЕТСЯ палиндромом.\n";
    } else {
        std::cout << "Результат: Массив НЕ является палиндромом.\n";
    }

    // Очистка памяти
    delete[] arr;
    delete[] reversedArr;
    arr = nullptr;
    reversedArr = nullptr;

    return 0;
}