#define NOMINMAX
#include <iostream>
#include <Windows.h>
#include <cmath>
#include <limits>

class Vector2D {
private:
    double x;
    double y;

public:
    // Конструктор по умолчанию
    Vector2D() {
        x = 0.0;
        y = 0.0;
        std::cout << "[Конструктор] Создан вектор (0, 0)\n";
    }
    // Конструктор с параметрами
    Vector2D(double newX, double newY) {
        x = newX;
        y = newY;
        std::cout << "[Конструктор] Создан вектор (" << x << ", " << y << ")\n";
    }
    // Деструктор
    ~Vector2D() {
        std::cout << "[Деструктор] Вектор (" << x << ", " << y << ") уничтожен\n";
    }
    // Сеттер (для изменения значений)
    void set(double newX, double newY) {
        x = newX;
        y = newY;
    }
    // Метод вывода
    void print() const {
        std::cout << "Вектор: (" << x << ", " << y << ")\n";
    }
    // Метод вычисления длины
    double length() const {
        return std::sqrt(x * x + y * y);
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    std::cout << "Создание первого объекта (по умолчанию)\n";
    Vector2D v1; // Вызовется конструктор по умолчанию
    std::cout << "\nСоздание второго объекта (с параметрами)\n";
    Vector2D v2(3.0, 4.0); // Вызовется конструктор с параметрами
    std::cout << "\nРабота с объектами\n";
    v1.set(1.5, 2.5);
    v1.print();
    std::cout << "Длина v1: " << v1.length() << "\n";
    v2.print();
    std::cout << "Длина v2: " << v2.length() << "\n";
    std::cout << "\nКонец программы (вызов деструкторов)\n";
    
    return 0;
}