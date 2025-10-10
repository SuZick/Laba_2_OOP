#pragma once

#include "Printing_Devices.h"  // Включаем класс предметной области

class Container {
private:
    // Вложенная структура для элементов 
    struct Element {
        Printing_Devices device;  // Объект устройства 

    };

    Element* data_;         // Указатель на массив элементов (для статического вектора с указателями)
    int max_size_;          // Максимальная ёмкость (фиксированная)
    int current_size_;      // Текущее количество элементов

    // Приватные вспомогательные методы (DRY: для избежания повторений)
    bool is_full() const;   // Проверка на заполненность
    bool is_empty() const;  // Проверка на пустоту
      // Вспомогательный поиск
    void init(int size);
public:
    // Конструкторы
    Container();                            // По умолчанию (с фиксированным размером, например 10)
    Container(int max_size);                // Параметризованный (с указанным размером)
    Container(const Container& other);      // Копирования (глубокая копия для указателя)

    // Деструктор
    ~Container();

    // Методы интерфейса
    void add(const Printing_Devices& device);  // Добавление элемента (проверить на полноту)
    bool remove(int index);                    // Удаление по индексу (сдвиг элементов)
    void display() const;                      // Вывод содержимого (используй get_status() устройств)

    // Обработка: сортировка и поиск
    void sort_by_paper_count();                // Сортировка по количеству бумаги (или другому полю)
    int search_by_type(deviceType type) const; // Поиск по типу (возврат индекса или -1)
    int find_index_by_condition(const char* model) const;

    // Получение данных в виде массива
    Printing_Devices* to_array() const;        // Возврат копии в виде динамического массива (caller delete[])

    int get_size() const;
    static void print_array(Printing_Devices* arr, int size);

    Printing_Devices& operator[](int index);
    const Printing_Devices& operator[](int index) const;
};