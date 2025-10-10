#pragma once
#include <iostream>
#include <string>
enum class deviceType { Inkjet, Laser, ThreeD };

class Printing_Devices {
private:
    char* model_;
    deviceType type_;
    int paper_count_;
    bool status_; // is_on_ переименован в status_ для ясности
    static int device_count_;

public:
    Printing_Devices();
    Printing_Devices(const char* model, deviceType type, int paper_count);
    Printing_Devices(const Printing_Devices& other);
    ~Printing_Devices();
    std::string get_type_name() const;
    void turn_on();
    void turn_off();
    void print(const char* text);
    void get_status() const;
    const char* get_model() const;
    deviceType get_type() const;
    int get_paper_count() const;
    friend std::ostream& operator<<(std::ostream& os, const Printing_Devices& dev);
    bool operator<(const Printing_Devices& other) const;
    bool operator==(const Printing_Devices& other) const;
    Printing_Devices& operator=(const Printing_Devices& other);
};
