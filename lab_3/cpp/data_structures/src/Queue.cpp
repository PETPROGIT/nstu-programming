#include "Queue.h"
#include <utility>

Queue::Queue() : head(nullptr), tail(nullptr) {}
Queue::Queue(const Queue& other) : head(nullptr), tail(nullptr) {
    Node* curr = other.head;
    while (curr) { Push(curr->value); curr = curr->next; }
}
void Queue::Swap(Queue& other) { std::swap(head, other.head); std::swap(tail, other.tail); }
Queue& Queue::operator=(Queue other) { Swap(other); return *this; }
Queue::~Queue() {
    Node* curr = head;
    while (curr) { Node* temp = curr; curr = curr->next; delete temp; }
}
void Queue::Push(const std::string& value) {
    Node* newNode = new Node(value, nullptr);
    if (!tail) { head = newNode; tail = newNode; }
    else { tail->next = newNode; tail = newNode; }
}
std::string Queue::Pop() {
    if (!head) return "";
    Node* temp = head; std::string val = temp->value; head = head->next;
    if (!head) tail = nullptr;
    delete temp; return val;
}
void Queue::Read() const {
    Node* curr = head;
    while (curr) { std::cout << curr->value << ' '; curr = curr->next; }
    std::cout << std::endl;
}
void Queue::SaveBin(std::ostream& out) const {
    size_t count = 0; Node* curr = head;
    while (curr) { count++; curr = curr->next; }
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    curr = head;
    while (curr) {
        size_t len = curr->value.size();
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(curr->value.data(), len); curr = curr->next;
    }
}
void Queue::LoadBin(std::istream& in) {
    size_t count; in.read(reinterpret_cast<char*>(&count), sizeof(count));
    for (size_t i = 0; i < count; ++i) {
        size_t len; in.read(reinterpret_cast<char*>(&len), sizeof(len));
        std::string str(len, '\0'); in.read(&str[0], len); Push(str);
    }
}
void Queue::SaveText(std::ostream& out) const {
    size_t count = 0; Node* curr = head;
    while (curr) { count++; curr = curr->next; }
    out << count << " "; curr = head;
    while (curr) { out << curr->value << " "; curr = curr->next; }
}
void Queue::LoadText(std::istream& in) {
    size_t count; in >> count;
    for (size_t i = 0; i < count; ++i) { std::string str; in >> str; Push(str); }
}