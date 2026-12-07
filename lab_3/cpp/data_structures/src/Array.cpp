#include "Array.h"
#include <stdexcept>
#include <utility>

void Array::resize(size_t new_capacity) {
    std::string* new_data = new std::string[new_capacity];
    for (size_t i = 0; i < size; ++i) new_data[i] = data[i];
    delete[] data; data = new_data; capacity = new_capacity;
}

Array::Array() : data(nullptr), size(0), capacity(0) {}
Array::Array(const Array& other) : data(nullptr), size(0), capacity(0) {
    if (other.capacity > 0) {
        data = new std::string[other.capacity]; size = other.size; capacity = other.capacity;
        for (size_t i = 0; i < size; ++i) data[i] = other.data[i];
    }
}
void Array::Swap(Array& other) { std::swap(data, other.data); std::swap(size, other.size); std::swap(capacity, other.capacity); }
Array& Array::operator=(Array other) { Swap(other); return *this; }
Array::~Array() { delete[] data; }

void Array::PushBack(const std::string& value) {
    if (size == capacity) resize(capacity == 0 ? 1 : capacity * 2);
    data[size++] = value;
}
void Array::Insert(size_t index, const std::string& value) {
    if (index > size) throw std::out_of_range("Invalid array index");
    if (size == capacity) resize(capacity == 0 ? 1 : capacity * 2);
    for (size_t i = size; i > index; --i) data[i] = data[i - 1];
    data[index] = value; ++size;
}
const std::string& Array::Get(size_t index) const {
    if (index >= size) throw std::out_of_range("Invalid array index");
    return data[index];
}
void Array::Set(size_t index, const std::string& value) {
    if (index >= size) throw std::out_of_range("Invalid array index");
    data[index] = value;
}
std::string Array::RemoveAt(size_t index) {
    if (index >= size) throw std::out_of_range("Invalid array index");
    std::string removed = data[index];
    for (size_t i = index; i < size - 1; ++i) data[i] = data[i + 1];
    --size; return removed;
}
size_t Array::Length() const { return size; }
void Array::Read() const {
    for (size_t i = 0; i < size; ++i) std::cout << data[i] << ' ';
    std::cout << std::endl;
}
void Array::SaveBin(std::ostream& out) const {
    out.write(reinterpret_cast<const char*>(&size), sizeof(size));
    for (size_t i = 0; i < size; ++i) {
        size_t len = data[i].size();
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(data[i].data(), len);
    }
}
void Array::LoadBin(std::istream& in) {
    size_t new_size; in.read(reinterpret_cast<char*>(&new_size), sizeof(new_size));
    for (size_t i = 0; i < new_size; ++i) {
        size_t len; in.read(reinterpret_cast<char*>(&len), sizeof(len));
        std::string str(len, '\0'); in.read(&str[0], len); PushBack(str);
    }
}
void Array::SaveText(std::ostream& out) const {
    out << size << " ";
    for (size_t i = 0; i < size; ++i) out << data[i] << " ";
}
void Array::LoadText(std::istream& in) {
    size_t new_size; in >> new_size;
    for (size_t i = 0; i < new_size; ++i) { std::string str; in >> str; PushBack(str); }
}