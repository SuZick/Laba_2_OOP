#define _CRT_SECURE_NO_WARNINGS
#include "Printing_Devices.h"
#include <iostream>
#include <cstring>

using namespace std;

// Инициализация статического поля (обязательно в Visual Studio, начальное значение 0)
int Printing_Devices::device_count_ = 0;

// Конструктор по умолчанию: задает начальные значения, выделяет память для пустой строки, увеличивает счетчик
Printing_Devices::Printing_Devices()
    : type_(deviceType::Inkjet), paper_count_(0), status_(false) {
    model_ = new char[1];
    if (model_ == nullptr) {
        throw runtime_error("Memory allocation failed for model_");
    }
    model_[0] = '\0'; // Завершающий нуль
    device_count_++;  // Увеличение счетчика экземпляров
}

// Параметризованный конструктор: полная инициализация указателя с копированием, установка других полей
Printing_Devices::Printing_Devices(const char* model, deviceType type, int paper_count)
    : type_(type), paper_count_(paper_count), status_(false) {
    if (model == nullptr || paper_count < 0) {
        throw invalid_argument("Invalid model or paper count");
    }
    model_ = new char[strlen(model) + 1];
    if (model_ == nullptr) {
        throw runtime_error("Memory allocation failed for model_");
    }
    strcpy(model_, model);
}

// Конструктор копирования: глубокая копия указателя для безопасной передачи по значению
Printing_Devices::Printing_Devices(const Printing_Devices& other)
    : type_(other.type_), paper_count_(other.paper_count_), status_(other.status_) {
    model_ = new char[strlen(other.model_) + 1];
    if (model_ == nullptr) {
        throw runtime_error("Memory allocation failed for model_");
    }
    strcpy(model_, other.model_);
}

// Деструктор: освобождает память указателя, уменьшает счетчик
Printing_Devices::~Printing_Devices() {
    delete[] model_; // Освобождение памяти
    model_ = nullptr; // Предотвращение двойного удаления
    device_count_--;  // Уменьшение счетчика экземпляров
    cout << "Device is destroyed. Count of devices: " << device_count_ << endl;
}

// Вспомогательная функция: возвращает читаемое имя типа устройства
std::string Printing_Devices::get_type_name() const {
    switch (type_) {
    case deviceType::Inkjet:
        return "Inkjet-printer";
    case deviceType::Laser:
        return "Laser-printer";
    case deviceType::ThreeD:
        return "3D-printer";
    default:
        return "Unknown";
    }
}

// Включает устройство и выводит уведомление
void Printing_Devices::turn_on() {
    if (!status_) {
        status_ = true;
        cout << "Device " << model_ << " turned on." << endl;
    }
}

// Выключает устройство и выводит уведомление
void Printing_Devices::turn_off() {
    if (status_) {
        status_ = false;
        cout << "Device " << model_ << " turned off." << endl;
    }
}

// Печатает текст, если устройство включено и есть бумага, уменьшает количество бумаги
void Printing_Devices::print(const char* text) {
    if (!status_) {
        cout << "Error: Device " << model_ << " is turned off." << endl;
        return;
    }
    if (paper_count_ <= 0) {
        cout << "Error: Paper is over for " << model_ << "." << endl;
        return;
    }
    cout << "[" << model_ << "] Print: " << (text ? text : "null") << endl;
    paper_count_--;
}

// Выводит статус устройства
void Printing_Devices::get_status() const {
    cout << "Model: " << (model_ ? model_ : "null") << ", Type: " << get_type_name()
        << ", Paper count: " << paper_count_ << ", Status: "
        << (status_ ? "Turned on" : "Turned off") << endl;
}

// Функция доступа: возвращает имя модели
const char* Printing_Devices::get_model() const {
    return model_;
}

// Функция доступа: возвращает тип устройства
deviceType Printing_Devices::get_type() const {
    return type_;
}

// Функция доступа: возвращает количество бумаги
int Printing_Devices::get_paper_count() const {
    return paper_count_;
}

std::ostream& operator<<(std::ostream& os, const Printing_Devices& dev) {
    os << "Model: " << (dev.model_ ? dev.model_ : "null")
        << ", Type: " << dev.get_type_name()
        << ", Paper count: " << dev.paper_count_
        << ", Status: " << (dev.status_ ? "Turned on" : "Turned off");
    return os;
}

bool Printing_Devices:: operator<(const Printing_Devices& other) const
{
    return this->paper_count_ < other.paper_count_;
}
bool Printing_Devices:: operator==(const Printing_Devices& other) const
{
    return (strcmp(this->model_, other.model_) == 0 && (this->type_ == other.type_));
}

Printing_Devices& Printing_Devices::operator=(const Printing_Devices& other) {
    if (this == &other) return *this; // защита от самоприсваивания

    delete[] model_; // освобождаем старую память

    type_ = other.type_;
    paper_count_ = other.paper_count_;
    status_ = other.status_;

    model_ = new char[strlen(other.model_) + 1];
    strcpy(model_, other.model_);

    return *this;
}