#define NOMINMAX
#include <iostream>
#include <Windows.h>
#include <cmath>

// Класс Точки
class Point {
private:
    double x;
    double y;
public:
    Point(double x = 0, double y = 0) : x(x), y(y) {}
    
    double getX() const { return x; }
    double getY() const { return y; }
};

// Основной класс Отрезка
class Line {
private:
    Point start;
    Point end;
    int lineId; // Уникальный ID для наглядности
public:
    // Конструктор с параметрами (вызывается при создании оригинала)
    Line(double x1, double y1, double x2, double y2, int id) 
        : start(x1, y1), end(x2, y2), lineId(id) {
        std::cout << "[Обычный конструктор] Создан отрезок ID: " << lineId << "\n";
    }
    // Конструктор копирования
    Line(const Line& other) 
        : start(other.start), end(other.end), lineId(other.lineId) {
        std::cout << "[Конструктор копирования] Создана копия отрезка ID: " << lineId << "\n";
    }
    // Деструктор
    ~Line() {
        std::cout << "[Деструктор] Отрезок ID: " << lineId << " уничтожен\n";
    }
    void print() const {
        std::cout << "Отрезок ID " << lineId 
                  << ": (" << start.getX() << ", " << start.getY() << ") -> "
                  << "(" << end.getX() << ", " << end.getY() << ")\n";
    }
    double length() const {
        double dx = end.getX() - start.getX();
        double dy = end.getY() - start.getY();
        return std::sqrt(dx * dx + dy * dy);
    }
    // Сеттер для изменения ID (чтобы показать, что копия независима)
    void setLineId(int newId) { lineId = newId; }
};
// Функция, принимающая отрезок по значению (для демонстрации вызова копирования)
void processLine(Line l) {
    std::cout << "[Внутри функции processLine]\n";
    l.print();
}
int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    std::cout << "1. Создание оригинала\n";
    Line original(0, 0, 3, 4, 1);
    original.print();
    std::cout << "\n2. Явный вызов конструктора копирования\n";
    Line copy(original); // Вызов конструктора копирования
    copy.print();
    std::cout << "\n3. Присваивание через '='\n";
    Line copy2 = original; 
    copy2.print();
    std::cout << "\n4. Передача в функцию по значению\n";
    processLine(original); // Здесь тоже вызовется конструктор копирования
    std::cout << "\n5. Демонстрация независимости копии\n";
    copy.setLineId(2); // Меняем ID у копии
    std::cout << "ID оригинала: 1\n";
    std::cout << "ID измененной копии: 2\n";
    std::cout << "\nКонец программы\n";
    return 0;
}