#define _CRT_SECURE_NO_WARNINGS
#include "Printing_Devices.h"
#include <iostream>
#include <cstring>

using namespace std;

// ������������� ������������ ���� (����������� � Visual Studio, ��������� �������� 0)
int Printing_Devices::device_count_ = 0;

// ����������� �� ���������: ������ ��������� ��������, �������� ������ ��� ������ ������, ����������� �������
Printing_Devices::Printing_Devices()
    : type_(deviceType::Inkjet), paper_count_(0), status_(false) {
    model_ = new char[1];
    if (model_ == nullptr) {
        throw runtime_error("Memory allocation failed for model_");
    }
    model_[0] = '\0'; // ����������� ����
    device_count_++;  // ���������� �������� �����������
}

// ����������������� �����������: ������ ������������� ��������� � ������������, ��������� ������ �����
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

// ����������� �����������: �������� ����� ��������� ��� ���������� �������� �� ��������
Printing_Devices::Printing_Devices(const Printing_Devices& other)
    : type_(other.type_), paper_count_(other.paper_count_), status_(other.status_) {
    model_ = new char[strlen(other.model_) + 1];
    if (model_ == nullptr) {
        throw runtime_error("Memory allocation failed for model_");
    }
    strcpy(model_, other.model_);
}

// �������� ������������: ��������� ����� �������� ������, ������ ������������� ����� ������
Printing_Devices& Printing_Devices::operator=(const Printing_Devices& other) {
    if (this != &other) {
        delete[] model_;
        model_ = new char[strlen(other.model_) + 1];
        if (model_ == nullptr) {
            throw runtime_error("Memory allocation failed for model_");
        }
        strcpy(model_, other.model_);
        type_ = other.type_;
        paper_count_ = other.paper_count_;
        status_ = other.status_;
    }
    return *this;
}

// ����������: ����������� ������ ���������, ��������� �������
Printing_Devices::~Printing_Devices() {
    delete[] model_; // ������������ ������
    model_ = nullptr; // �������������� �������� ��������
    device_count_--;  // ���������� �������� �����������
    cout << "Device is destroyed. Count of devices: " << device_count_ << endl;
}

// ��������������� �������: ���������� �������� ��� ���� ����������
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

// �������� ���������� � ������� �����������
void Printing_Devices::turn_on() {
    if (!status_) {
        status_ = true;
        cout << "Device " << model_ << " turned on." << endl;
    }
}

// ��������� ���������� � ������� �����������
void Printing_Devices::turn_off() {
    if (status_) {
        status_ = false;
        cout << "Device " << model_ << " turned off." << endl;
    }
}

// �������� �����, ���� ���������� �������� � ���� ������, ��������� ���������� ������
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

// ������� ������ ����������
void Printing_Devices::get_status() const {
    cout << "Model: " << (model_ ? model_ : "null") << ", Type: " << get_type_name()
        << ", Paper count: " << paper_count_ << ", Status: "
        << (status_ ? "Turned on" : "Turned off") << endl;
}

// ������� �������: ���������� ��� ������
const char* Printing_Devices::get_model() const {
    return model_;
}

// ������� �������: ���������� ��� ����������
deviceType Printing_Devices::get_type() const {
    return type_;
}

// ������� �������: ���������� ���������� ������
int Printing_Devices::get_paper_count() const {
    return paper_count_;
}