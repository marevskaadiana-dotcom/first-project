#define NOMINMAX
#include <iostream>
#include <Windows.h>
#include <cmath> // Для вычисления квадратного корня (sqrt)
#include <limits>

// Создание класса
class Vector2D {
public: // Поля и методы доступны извне (открытые)
    double x;
    double y;
    // Метод для задания значений (set)
    void set(double newX, double newY) {
        x = newX;
        y = newY;
    }
    // Метод для вывода на экран (print)
    void print() const {
        std::cout << "Вектор: (" << x << ", " << y << ")\n";
    }
    // Метод для вычисления длины (length)
    // Длина вектора вычисляется по формуле: sqrt(x^2 + y^2)
    double length() const {
        return std::sqrt(x * x + y * y);
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    // Создаем объект (экземпляр класса) Vector2D
    Vector2D v1;
    double inputX, inputY;
    // Ввод координат с защитой от ошибок
    std::cout << "Введите координату X: ";
    while (!(std::cin >> inputX)) {
        std::cout << "ОШИБКА! Введите число: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << "Введите координату Y: ";
    while (!(std::cin >> inputY)) {
        std::cout << "ОШИБКА! Введите число: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    // Вызываем метод set, чтобы задать значения полям объекта
    v1.set(inputX, inputY);

    std::cout << "\nРезультат\n";
    // Вызываем метод print, чтобы вывести вектор
    v1.print();
    // Вызываем метод length и выводим длину
    std::cout << "Длина вектора: " << v1.length() << "\n";
    // Прямой доступ к открытым полям (так как они public)
    std::cout << "\nПрямой доступ к полям: v1.x = " << v1.x << ", v1.y = " << v1.y << "\n";

    return 0;
}