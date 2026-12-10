#define NOMINMAX
#include <iostream>
#include <Windows.h>
#include <cstdlib>
#include <ctime>
#include <thread> // для работы с потоками
#include <chrono> // для работы с временем

// Функция для создания двумерного динамического массива
int** createGrid(int rows, int cols) {
    int** grid = new int*[rows];
    for (int i = 0; i < rows; i++) {
        grid[i] = new int[cols](); // () инициализирует нулями
    }
    return grid;
}

// Функция для удаления двумерного динамического массива
void deleteGrid(int** grid, int rows) {
    for (int i = 0; i < rows; i++) {
        delete[] grid[i]; // Удаляем каждую строку
    }
    delete[] grid; // Удаляем массив указателей на строки
}

// Функция для вывода поля на экран
void printGrid(int** grid, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (grid[i][j] == 1) {
                std::cout << "█ "; // Живая клетка
            } else {
                std::cout << ". "; // Мертвая клетка
            }
        }
        std::cout << "\n";
    }
}

// Функция для подсчета живых соседей вокруг клетки (i, j)
int countNeighbors(int** grid, int rows, int cols, int r, int c) {
    int count = 0;
    // Проверяем 8 направлений вокруг клетки
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Пропускаем саму клетку
            int newRow = (r + i + rows) % rows; // Зацикливаем края поля (тор)
            int newCol = (c + j + cols) % cols;
            count += grid[newRow][newCol];
        }
    }
    return count;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    int rows, cols, generations;
    std::cout << "Введите количество строк: ";
    std::cin >> rows;
    std::cout << "Введите количество столбцов: ";
    std::cin >> cols;
    std::cout << "Введите количество поколений для симуляции: ";
    std::cin >> generations;
    // Создаем два поля (текущее и следующее)
    int** currentGrid = createGrid(rows, cols);
    int** nextGrid = createGrid(rows, cols);
    // Инициализация случайными числами (30% живых клеток)
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            currentGrid[i][j] = (std::rand() % 100 < 30) ? 1 : 0;
        }
    }

    // Цикл симуляции
    for (int gen = 0; gen < generations; gen++) {
    for (int i = 0; i < 1; i++) {
    std::cout << "\n"; 
} // Очистка экрана 
        std::cout << "=== ПОКОЛЕНИЕ " << gen + 1 << " ===\n";
        printGrid(currentGrid, rows, cols);
        // Вычисляем следующее поколение
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                int neighbors = countNeighbors(currentGrid, rows, cols, i, j);
                if (currentGrid[i][j] == 1) {
                    // Правило 1 и 2: Живая клетка выживает при 2 или 3 соседях, иначе умирает
                    if (neighbors == 2 || neighbors == 3) {
                        nextGrid[i][j] = 1;
                    } else {
                        nextGrid[i][j] = 0;
                    }
                } else {
                    // Правило 4: Мертвая клетка оживает при ровно 3 соседях
                    if (neighbors == 3) {
                        nextGrid[i][j] = 1;
                    } else {
                        nextGrid[i][j] = 0;
                    }
                }
            }
        }

        // Копируем следующее поколение в текущее
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                currentGrid[i][j] = nextGrid[i][j];
            }
        }

        // Пауза для визуализации (500 мс)
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    // Очистка памяти
    deleteGrid(currentGrid, rows);
    deleteGrid(nextGrid, rows);

    return 0;
}