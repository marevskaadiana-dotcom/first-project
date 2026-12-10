#define NOMINMAX
#include <iostream>
#include <Windows.h>
#include <iomanip>
#include <cstdlib>
#include <ctime>

class Image {
private:
    int rows;
    int cols;
    int** pixels; // Динамическая матрица
    // Вспомогательный метод для выделения памяти
    void allocateMemory() {
        pixels = new int*[rows];
        for (int i = 0; i < rows; i++) {
            pixels[i] = new int[cols]();
        }
    }
public:
    // Конструктор с параметрами (создает случайное изображение)
    Image(int r, int c) : rows(r), cols(c) {
        allocateMemory();
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                pixels[i][j] = std::rand() % 256; // Значения от 0 до 255 (оттенки серого)
            }
        }
        std::cout << "[Конструктор] Изображение " << rows << "x" << cols << " создано.\n";
    }
    // Глубокий конструктор копирования
    Image(const Image& other) : rows(other.rows), cols(other.cols) {
        allocateMemory(); // Выделяем новую память под копию
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                pixels[i][j] = other.pixels[i][j]; // Копируем значения
            }
        }
        std::cout << "[Конструктор копирования] Создана глубокая копия.\n";
    }
    // Деструктор
    ~Image() {
        for (int i = 0; i < rows; i++) {
            delete[] pixels[i];
        }
        delete[] pixels;
        std::cout << "[Деструктор] Память изображения освобождена.\n";
    }
    // Методы доступа к пикселям
    int getPixel(int r, int c) const {
        if (r >= 0 && r < rows && c >= 0 && c < cols) return pixels[r][c];
        return -1; // Ошибка
    }
    void setPixel(int r, int c, int value) {
        if (r >= 0 && r < rows && c >= 0 && c < cols) {
            pixels[r][c] = (value < 0) ? 0 : (value > 255) ? 255 : value; // Валидация 0-255
        }
    }
    // Инверсия цветов (255 - value)
    void invert() {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                pixels[i][j] = 255 - pixels[i][j];
            }
        }
    }
    // Оттенки серого (упрощенно - просто усреднение или затемнение)
    void grayscale() {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                // Упрощенный алгоритм: делаем значение более "серым" (уменьшаем контраст)
                pixels[i][j] = (pixels[i][j] + 128) / 2;
            }
        }
    }
    // Вывод в консоль (ASCII-арт)
    void printAscii() const {
        const char* chars = " .:-=+*#%@"; // Символы от темного к светлому
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                int value = pixels[i][j];
                // Переводим 0-255 в индексы 0-9
                int index = (value * 9) / 255;
                std::cout << chars[index] << chars[index]; // Дублируем для квадратности
            }
            std::cout << "\n";
        }
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    std::cout << "1. Создание оригинала\n";
    Image img1(5, 10);
    img1.printAscii();
    std::cout << "\n2. Проверка глубокого копирования\n";
    Image img2 = img1; // Вызов конструктора копирования
    std::cout << "\n3. Изменяем копию (инверсия)\n";
    img2.invert();
    std::cout << "Копия после инверсии:\n";
    img2.printAscii();
    std::cout << "\n4. Проверка, что оригинал не изменился\n";
    std::cout << "Оригинал остался прежним:\n";
    img1.printAscii();
    std::cout << "\n5. Конец программы (вызов деструкторов)\n";
    return 0;
}