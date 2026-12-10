#define NOMINMAX
#include <iostream>
#include <Windows.h>

// Класс, который мы будем хранить в умном указателе
class Resource {
public:
    int id;
    Resource(int id) : id(id) { 
        std::cout << "Ресурс " << id << " создан.\n"; 
    }
    ~Resource() { 
        std::cout << "Ресурс " << id << " уничтожен.\n"; 
    }
    void print() { 
        std::cout << "Я ресурс с ID: " << id << "\n"; 
    }
};

// Умный указатель (Shared Pointer)
template <typename T>
class SmartPointer {
private:
    T* ptr;       // Сам указатель на данные
    int* refCount; // Указатель на счетчик ссылок (разделяемый между копиями)

public:
    // Конструктор
    SmartPointer(T* p = nullptr) : ptr(p), refCount(nullptr) {
        if (ptr != nullptr) {
            refCount = new int(1); // Создаем счетчик, равный 1
        }
    }

    // Конструктор копирования (увеличиваем счетчик)
    SmartPointer(const SmartPointer& other) : ptr(other.ptr), refCount(other.refCount) {
        if (refCount != nullptr) {
            (*refCount)++; // Увеличиваем количество ссылок на объект
        }
    }

    // Оператор присваивания (освобождаем старое, копируем новое)
    SmartPointer& operator=(const SmartPointer& other) {
        if (this != &other) { // Защита от самоприсваивания
            release(); // Освобождаем текущий ресурс
            
            ptr = other.ptr;
            refCount = other.refCount;
            if (refCount != nullptr) {
                (*refCount)++;
            }
        }
        return *this;
    }

    // Деструктор (уменьшает счетчик, удаляет при 0)
    ~SmartPointer() {
        release();
    }

    // Перегрузка оператора разыменования (*)
    T& operator*() const {
        if (ptr == nullptr) {
            throw std::runtime_error("Разыменование пустого указателя!");
        }
        return *ptr;
    }

    // Перегрузка оператора стрелки (->)
    T* operator->() const {
        if (ptr == nullptr) {
            throw std::runtime_error("Обращение к пустому указателю!");
        }
        return ptr;
    }

    // Получение количества ссылок (для проверки)
    int getRefCount() const {
        return (refCount != nullptr) ? *refCount : 0;
    }

    // Валидация: проверка на пустоту
    bool isNull() const {
        return ptr == nullptr;
    }

private:
    // Вспомогательный метод для освобождения памяти
    void release() {
        if (refCount != nullptr) {
            (*refCount)--; // Уменьшаем счетчик
            if (*refCount == 0) {
                delete ptr;      // Удаляем данные
                delete refCount; // Удаляем счетчик
                std::cout << "[SmartPointer] Память полностью освобождена.\n";
            }
        }
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    std::cout << "Тест умного указателя\n";
    // Создаем первый указатель
    SmartPointer<Resource> sp1(new Resource(101));
    std::cout << "Ссылок на sp1: " << sp1.getRefCount() << "\n";
    // Создаем копию (счетчик должен стать 2)
    SmartPointer<Resource> sp2 = sp1;
    std::cout << "Ссылок после копирования: " << sp2.getRefCount() << "\n";
    // Работаем через умный указатель (вызов метода)
    sp2->print();
    // Создаем третью ссылку
    SmartPointer<Resource> sp3;
    sp3 = sp1;
    std::cout << "Ссылок после присваивания: " << sp3.getRefCount() << "\n";
    // Проверка на валидность
    if (!sp1.isNull()) {
        std::cout << "sp1 содержит данные.\n";
    }

    // Блок выхода из области видимости
    {
        std::cout << "\n[Вход во внутренний блок]\n";
        SmartPointer<Resource> sp4 = sp1; // Счетчик стал 4
        std::cout << "Ссылок: " << sp4.getRefCount() << "\n";
        std::cout << "[Выход из внутреннего блока]\n";
    } // Здесь sp4 уничтожается, счетчик падает до 3

    std::cout << "\nСсылок после удаления sp4: " << sp1.getRefCount() << "\n";

    std::cout << "\nКонец программы (уничтожение указателей)\n";
    return 0;
}