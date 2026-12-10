#define NOMINMAX
#include <iostream>
#include <Windows.h>
#include <cmath>
#include <limits>

// Вспомогательный класс Точки (используется внутри Line)
class Point {
private:
    double x;
    double y;
public:
    // Конструктор по умолчанию
    Point() : x(0), y(0) {}
    // Конструктор с параметрами
    Point(double x, double y) : x(x), y(y) {}
    // Геттеры
    double getX() const { return x; }
    double getY() const { return y; }
    // Сеттеры (с простейшей валидацией, хотя для координат она не нужна)
    void setX(double newX) { x = newX; }
    void setY(double newY) { y = newY; }
};

// Основной класс Отрезка
class Line {
private:
    Point start;
    Point end;
public:
    // Метод для задания координат обеих точек
    void set(double x1, double y1, double x2, double y2) {
        start.setX(x1);
        start.setY(y1);
        end.setX(x2);
        end.setY(y2);
    }
    // Метод для вывода координат
    void print() const {
        std::cout << "Отрезок: начало (" << start.getX() << ", " << start.getY() 
                  << "), конец (" << end.getX() << ", " << end.getY() << ")\n";
    }
    // Метод для вычисления длины отрезка
    double length() const {
        double dx = end.getX() - start.getX();
        double dy = end.getY() - start.getY();
        return std::sqrt(dx * dx + dy * dy);
    }
    // Метод для вычисления наклона (углового коэффициента)
    double slope() const {
        double dx = end.getX() - start.getX();
        double dy = end.getY() - start.getY();
        
        // Если отрезок вертикальный, наклона не существует (деление на ноль)
        if (dx == 0) {
            return NAN; // NAN (Not a Number) - не число
        }
        return dy / dx;
    }
    // Метод проверки на горизонтальность
    bool isHorizontal() const {
        return start.getY() == end.getY();
    }
    // Метод проверки на вертикальность
    bool isVertical() const {
        return start.getX() == end.getX();
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    Line myLine;
    double x1, y1, x2, y2;
    std::cout << "Ввод координат отрезка\n";
    std::cout << "Введите X1: "; std::cin >> x1;
    std::cout << "Введите Y1: "; std::cin >> y1;
    std::cout << "Введите X2: "; std::cin >> x2;
    std::cout << "Введите Y2: "; std::cin >> y2;

    // Задаем значения через сеттер
    myLine.set(x1, y1, x2, y2);

    std::cout << "\nРезультаты\n";
    myLine.print();
    std::cout << "Длина отрезка: " << myLine.length() << "\n";
    // Вывод наклона с проверкой на вертикальность
    if (myLine.isVertical()) {
        std::cout << "Наклон: не существует (вертикальная линия)\n";
    } else {
        std::cout << "Наклон: " << myLine.slope() << "\n";
    }
    // Проверки
    std::cout << "Горизонтальный? " << (myLine.isHorizontal() ? "Да" : "Нет") << "\n";
    std::cout << "Вертикальный?  " << (myLine.isVertical() ? "Да" : "Нет") << "\n";

    return 0;
}