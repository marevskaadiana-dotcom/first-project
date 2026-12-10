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
    // Проверка на корректность размера
    if (size <= 0) {
        std::cout << "ОШИБКА: Размер должен быть больше нуля!\n";
        return 1;
    }

    // Создание динамического массива
    // Выделяем память в куче под 'size' элементов типа int
    int* arr = new int[size];
    // Инициализация генератора случайных чисел
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    // Заполнение массива
    std::cout << "Сгенерированный массив: ";
    for (int i = 0; i < size; i++) {
        // Генерируем числа от 0 до 9 (чтобы нули точно попадались)
        arr[i] = std::rand() % 10; 
        std::cout << arr[i] << " ";
    }
    std::cout << "\n\n";

    // Поиск первого нулевого элемента
    int firstZeroIndex = -1; // По умолчанию -1 (не найдено)
    for (int i = 0; i < size; i++) {
        if (arr[i] == 0) {
            firstZeroIndex = i;
            break;
        }
    }

    // Вывод результата
    if (firstZeroIndex != -1) {
        std::cout << "Индекс первого нулевого элемента: " << firstZeroIndex << "\n";
    } else {
        std::cout << "В массиве нет нулевых элементов (-1).\n";
    }

    // Освождение памяти
    delete[] arr;
    arr = nullptr; // Защита от "висячего" указателя

    return 0;
}