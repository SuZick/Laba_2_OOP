#include "Container.h"
#include <iostream>
using namespace std;


void Container::init(int size)
{ 
    current_size_ = 0;
    data_ = nullptr;
    if (size <= 0)
    {
        cout << "Error, size is't correct" << endl;
        max_size_ = 0;
        return;
        data_ = nullptr;
    }
    max_size_ = size;
    current_size_ = 0;
    data_ = new Element[max_size_];

}


// ����������� �� ���������
Container::Container()
    : max_size_(10)
{
    init(10);
}


Container::Container(int max_size)
    : max_size_(0)
{
    init(max_size);
    
}

Container::Container(const Container& other)
    : max_size_(0)
{
    init(other.max_size_);
    if (max_size_ == 0)
    {
        cout << "Error, size is't correct" << endl;
        return;
    }
    current_size_ = other.current_size_;
    for (int i = 0; i < current_size_; i++)
    {
        data_[i].device = other.data_[i].device;
    }
}

Container::~Container()
{
    if (data_ != nullptr)
    {
        delete[] data_;
        data_ = nullptr;
    }
}

bool Container::is_full() const
{
    return current_size_ >= max_size_;
}

void Container::add(const Printing_Devices& device)
{
    if (is_full()) {
        cout << "Error, container is full" << endl;
        return;
    }
    data_[current_size_].device = device;
    current_size_++;
}

bool Container::is_empty() const 
{
    return current_size_ == 0;
}

void Container::display() const 
{
    if (is_empty())
    {
        cout << "Error, container is empty" << endl;
        return;
    }
    cout << "Container contents: " << endl;
    for (int i = 0; i < current_size_; i++)
    {

        cout << " Device #" << i + 1 << ": " << data_[i].device << endl;
    }
 }
bool Container::remove(int index)
{
    if (is_empty())
    {
        cout << "Error, container is empty" << endl;
        return false;
    }

    if (index >= current_size_ || index < 0)
    {
        cout << "Error, inccorect index" << endl;
        return false;
    }

    for (int i = index; i < current_size_ - 1; i++)
    {
        data_[i].device = data_[i + 1].device;
    }

    current_size_--;
    return true;
}

void Container::sort_by_paper_count()
{
    if (is_empty())
    {
        cout << "Error, conrainer is empty," << endl;
        return;
    }

    for (int i = 0; i < current_size_ - 1; i++)
    {
        for (int j = 0; j < current_size_ - 1 - i; j++)
        {
            
            if (data_[j + 1].device < data_[j].device) {
                Element temp = data_[j];
                data_[j] = data_[j + 1];
                data_[j + 1] = temp;
            }
        }
    }
}
int Container::search_by_type(deviceType type) const
{
    if (is_empty())
    {
        cout << "Error, container is empty " << endl;
        return -1;
    }
    for (int i = 0; i < current_size_; i++)
    {
        if (data_[i].device.get_type() == type)
        {
            return i;
        }
    }
    cout << "Device with type " << static_cast<int>(type) << " could not find " << endl;
    return -1;
}
Printing_Devices* Container::to_array() const
{
    if (is_empty())
    {
        cout << "Error, container is empty" << endl;
        return nullptr;
    }

    Printing_Devices* result = new Printing_Devices[current_size_];
    for (int i = 0; i < current_size_; i++)
    {
        result[i] = data_[i].device;
    }
    return result;
}
int Container::find_index_by_condition(const char* model) const {
    // ���������, ���� �� ���������
    if (is_empty()) {
        cout << "������: ��������� ����!" << endl;
        return -1;
    }

    // ������ ��������� ������ ��� ���������
    Printing_Devices temp(model, deviceType::Inkjet, 0);
    
    // ���������� ��������
    for (int i = 0; i < current_size_; i++) {
        if (data_[i].device == temp) {
            return i;  // ���������� ������ ������� ����������
        }
    }

    cout << "���������� � ������� " << model << " �� �������." << endl;
    return -1;  // ���� �� �������, ���������� -1
}



int Container::get_size() const {
    return current_size_;
}

void Container::print_array(Printing_Devices* arr, int size)
{
    if (arr == nullptr || size <= 0) {
        cout << "Error, array is empty or size is incorrect" << endl;
        return;
    }
    cout << "Array contents: " << endl;
    for (int i = 0; i < size; i++) {
        cout << " Device #" << i + 1 << ": ";
        arr[i].get_status();
	}
}

Printing_Devices& Container::operator[](int index)
{
    if (index < 0 || index >= current_size_)
    {
        cout << "Error, index out of range" << endl;
        return data_[0].device;
    }
    return data_[index].device;
}
const Printing_Devices& Container::operator[](int index) const
{
    if (index < 0 || index >= current_size_)
    {
        cout << "Error, index out of range" << endl;
        return data_[0].device;
    }
    return data_[index].device;
}


