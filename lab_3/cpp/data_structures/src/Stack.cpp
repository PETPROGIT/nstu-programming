#include "Stack.h"
#include <utility>
#include <vector>

Stack::Stack() : top(nullptr) {}
Stack::Stack(const Stack& other) : top(nullptr) {
    if (!other.top) return;
    Stack tempStack; Node* curr = other.top;
    while (curr) { tempStack.Push(curr->value); curr = curr->next; }
    while (tempStack.top) { Push(tempStack.Pop()); }
}
void Stack::Swap(Stack& other) { std::swap(top, other.top); }
Stack& Stack::operator=(Stack other) { Swap(other); return *this; }
Stack::~Stack() {
    Node* curr = top;
    while (curr) { Node* temp = curr; curr = curr->next; delete temp; }
}
void Stack::Push(const std::string& value) { top = new Node(value, top); }
std::string Stack::Pop() {
    if (!top) return "";
    Node* temp = top; std::string val = temp->value; top = top->next; delete temp; return val;
}
void Stack::Read() const {
    Node* curr = top;
    while (curr) { std::cout << curr->value << ' '; curr = curr->next; }
    std::cout << std::endl;
}
void Stack::SaveBin(std::ostream& out) const {
    size_t count = 0; Node* curr = top;
    while (curr) { count++; curr = curr->next; }
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    curr = top;
    while (curr) {
        size_t len = curr->value.size();
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(curr->value.data(), len); curr = curr->next;
    }
}
void Stack::LoadBin(std::istream& in) {
    size_t count; in.read(reinterpret_cast<char*>(&count), sizeof(count));
    std::vector<std::string> temp;
    for (size_t i = 0; i < count; ++i) {
        size_t len; in.read(reinterpret_cast<char*>(&len), sizeof(len));
        std::string str(len, '\0'); in.read(&str[0], len); temp.push_back(str);
    }
    for (auto it = temp.rbegin(); it != temp.rend(); ++it) Push(*it);
}
void Stack::SaveText(std::ostream& out) const {
    size_t count = 0; Node* curr = top;
    while (curr) { count++; curr = curr->next; }
    out << count << " "; curr = top;
    while (curr) { out << curr->value << " "; curr = curr->next; }
}
void Stack::LoadText(std::istream& in) {
    size_t count; in >> count; std::vector<std::string> temp(count);
    for (size_t i = 0; i < count; ++i) in >> temp[i];
    for (auto it = temp.rbegin(); it != temp.rend(); ++it) Push(*it);
}