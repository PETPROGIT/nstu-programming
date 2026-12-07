#include "LinkedList.h"
#include <utility>

LinkedList::LinkedList() : head(nullptr), tail(nullptr) {}
LinkedList::LinkedList(const LinkedList& other) : head(nullptr), tail(nullptr) {
    Node* curr = other.head;
    while (curr) { PushBack(curr->value); curr = curr->next; }
}
void LinkedList::Swap(LinkedList& other) { std::swap(head, other.head); std::swap(tail, other.tail); }
LinkedList& LinkedList::operator=(LinkedList other) { Swap(other); return *this; }
LinkedList::~LinkedList() {
    Node* curr = head;
    while (curr) { Node* temp = curr; curr = curr->next; delete temp; }
}
void LinkedList::PushFront(const std::string& value) {
    Node* newNode = new Node(value, head, nullptr);
    if (head) head->prev = newNode; else tail = newNode;
    head = newNode;
}
void LinkedList::PushBack(const std::string& value) {
    Node* newNode = new Node(value, nullptr, tail);
    if (tail) tail->next = newNode; else head = newNode;
    tail = newNode;
}
void LinkedList::InsertBefore(const std::string& before_value, const std::string& value) {
    Node* curr = head;
    while (curr) {
        if (curr->value == before_value) {
            if (curr == head) PushFront(value);
            else {
                Node* newNode = new Node(value, curr, curr->prev);
                curr->prev->next = newNode; curr->prev = newNode;
            }
            return;
        }
        curr = curr->next;
    }
}
void LinkedList::InsertAfter(const std::string& after_value, const std::string& value) {
    Node* curr = head;
    while (curr) {
        if (curr->value == after_value) {
            if (curr == tail) PushBack(value);
            else {
                Node* newNode = new Node(value, curr->next, curr);
                curr->next->prev = newNode; curr->next = newNode;
            }
            return;
        }
        curr = curr->next;
    }
}
std::string LinkedList::PopFront() {
    if (!head) return "";
    Node* temp = head; std::string val = temp->value; head = head->next;
    if (head) head->prev = nullptr; else tail = nullptr;
    delete temp; return val;
}
std::string LinkedList::PopBack() {
    if (!tail) return "";
    Node* temp = tail; std::string val = temp->value; tail = tail->prev;
    if (tail) tail->next = nullptr; else head = nullptr;
    delete temp; return val;
}
std::string LinkedList::RemoveBefore(const std::string& before_value) {
    Node* curr = head;
    while (curr) {
        if (curr->value == before_value) {
            if (!curr->prev) return "";
            Node* toDelete = curr->prev; std::string val = toDelete->value;
            if (toDelete == head) { head = curr; curr->prev = nullptr; }
            else { toDelete->prev->next = curr; curr->prev = toDelete->prev; }
            delete toDelete; return val;
        }
        curr = curr->next;
    }
    return "";
}
std::string LinkedList::RemoveAfter(const std::string& after_value) {
    Node* curr = head;
    while (curr) {
        if (curr->value == after_value) {
            if (!curr->next) return "";
            Node* toDelete = curr->next; std::string val = toDelete->value;
            if (toDelete == tail) { tail = curr; curr->next = nullptr; }
            else { curr->next = toDelete->next; toDelete->next->prev = curr; }
            delete toDelete; return val;
        }
        curr = curr->next;
    }
    return "";
}
std::string LinkedList::Remove(const std::string& value) {
    Node* curr = head;
    while (curr) {
        if (curr->value == value) {
            std::string val = curr->value;
            if (curr == head) return PopFront();
            if (curr == tail) return PopBack();
            curr->prev->next = curr->next; curr->next->prev = curr->prev; delete curr; return val;
        }
        curr = curr->next;
    }
    return "";
}
bool LinkedList::Find(const std::string& value) const {
    Node* curr = head;
    while (curr) { if (curr->value == value) return true; curr = curr->next; }
    return false;
}
void LinkedList::Read() const {
    Node* curr = head;
    while (curr) { std::cout << curr->value << ' '; curr = curr->next; }
    std::cout << std::endl;
}
void LinkedList::ReadReverse() const {
    Node* curr = tail;
    while (curr) { std::cout << curr->value << ' '; curr = curr->prev; }
    std::cout << std::endl;
}
void LinkedList::SaveBin(std::ostream& out) const {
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
void LinkedList::LoadBin(std::istream& in) {
    size_t count; in.read(reinterpret_cast<char*>(&count), sizeof(count));
    for (size_t i = 0; i < count; ++i) {
        size_t len; in.read(reinterpret_cast<char*>(&len), sizeof(len));
        std::string str(len, '\0'); in.read(&str[0], len); PushBack(str);
    }
}
void LinkedList::SaveText(std::ostream& out) const {
    size_t count = 0; Node* curr = head;
    while (curr) { count++; curr = curr->next; }
    out << count << " "; curr = head;
    while (curr) { out << curr->value << " "; curr = curr->next; }
}
void LinkedList::LoadText(std::istream& in) {
    size_t count; in >> count;
    for (size_t i = 0; i < count; ++i) { std::string str; in >> str; PushBack(str); }
}