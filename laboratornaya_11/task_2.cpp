#define NOMINMAX
#include <iostream>
#include <Windows.h>
#include <limits>
#include <cstdlib>
#include <ctime>

// Прототип функции
int* findFirst(int* arr, int size, int value);

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    const int SIZE = 10;
    int arr[SIZE];
    // Заполняем массив случайными числами от 1 до 20
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    std::cout << "Сгенерированный массив: ";
    for (int i = 0; i < SIZE; i++) {
        arr[i] = std::rand() % 20 + 1;
        std::cout << arr[i] << " ";
    }
    std::cout << "\n\n";

    int target;
    std::cout << "Введите число для поиска: ";
    while (!(std::cin >> target)) {
        std::cout << "ОШИБКА! Введите целое число: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    // Вызов функции
    int* resultPtr = findFirst(arr, SIZE, target);

    // Проверка результата
    if (resultPtr != nullptr) {
        int index = resultPtr - arr; // Вычисляем индекс
        std::cout << "\nЭлемент " << target << " найден!\n";
        std::cout << "Индекс элемента: " << index << "\n";
        std::cout << "Значение по указателю: " << *resultPtr << "\n";
    } else {
        std::cout << "\nЭлемент " << target << " не найден в массиве.\n";
    }

    return 0;
}

// Определение функции
int* findFirst(int* arr, int size, int value) {
    for (int i = 0; i < size; i++) {
        if (*(arr + i) == value) {
            return (arr + i); // Возвращаем адрес найденного элемента
        }
    }
    
    // Если цикл завершился и совпадений не было, возвращаем пустой указатель
    return nullptr; 
}