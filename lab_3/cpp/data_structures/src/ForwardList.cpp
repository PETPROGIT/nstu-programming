#include "ForwardList.h"
#include <utility>

ForwardList::ForwardList() : head(nullptr) {}
ForwardList::ForwardList(const ForwardList& other) : head(nullptr) {
    Node* curr = other.head;
    while (curr) { PushBack(curr->value); curr = curr->next; }
}
void ForwardList::Swap(ForwardList& other) { std::swap(head, other.head); }
ForwardList& ForwardList::operator=(ForwardList other) { Swap(other); return *this; }
ForwardList::~ForwardList() {
    Node* curr = head;
    while (curr) { Node* temp = curr; curr = curr->next; delete temp; }
}
void ForwardList::PushFront(const std::string& value) { head = new Node(value, head); }
void ForwardList::PushBack(const std::string& value) {
    Node* newNode = new Node(value, nullptr);
    if (!head) { head = newNode; return; }
    Node* curr = head; while (curr->next) curr = curr->next;
    curr->next = newNode;
}
void ForwardList::InsertBefore(const std::string& before_value, const std::string& value) {
    if (!head) return;
    if (head->value == before_value) { PushFront(value); return; }
    Node* curr = head;
    while (curr->next) {
        if (curr->next->value == before_value) { curr->next = new Node(value, curr->next); return; }
        curr = curr->next;
    }
}
void ForwardList::InsertAfter(const std::string& after_value, const std::string& value) {
    Node* curr = head;
    while (curr) {
        if (curr->value == after_value) { curr->next = new Node(value, curr->next); return; }
        curr = curr->next;
    }
}
std::string ForwardList::PopFront() {
    if (!head) return "";
    Node* temp = head; std::string val = head->value; head = head->next; delete temp; return val;
}
std::string ForwardList::PopBack() {
    if (!head) return "";
    if (!head->next) { std::string val = head->value; delete head; head = nullptr; return val; }
    Node* curr = head; while (curr->next->next) curr = curr->next;
    std::string val = curr->next->value; delete curr->next; curr->next = nullptr; return val;
}
std::string ForwardList::RemoveBefore(const std::string& before_value) {
    if (!head || !head->next) return "";
    if (head->next->value == before_value) return PopFront();
    Node* curr = head;
    while (curr->next && curr->next->next) {
        if (curr->next->next->value == before_value) {
            Node* temp = curr->next; std::string val = temp->value; curr->next = temp->next; delete temp; return val;
        }
        curr = curr->next;
    }
    return "";
}
std::string ForwardList::RemoveAfter(const std::string& after_value) {
    Node* curr = head;
    while (curr) {
        if (curr->value == after_value) {
            if (curr->next) {
                Node* temp = curr->next; std::string val = temp->value; curr->next = temp->next; delete temp; return val;
            }
            return "";
        }
        curr = curr->next;
    }
    return "";
}
std::string ForwardList::Remove(const std::string& value) {
    if (!head) return "";
    if (head->value == value) return PopFront();
    Node* curr = head;
    while (curr->next) {
        if (curr->next->value == value) {
            Node* temp = curr->next; std::string val = temp->value; curr->next = temp->next; delete temp; return val;
        }
        curr = curr->next;
    }
    return "";
}
bool ForwardList::Find(const std::string& value) const {
    Node* curr = head;
    while (curr) { if (curr->value == value) return true; curr = curr->next; }
    return false;
}
void ForwardList::Read() const {
    Node* curr = head;
    while (curr) { std::cout << curr->value << ' '; curr = curr->next; }
    std::cout << std::endl;
}
void ForwardList::SaveBin(std::ostream& out) const {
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
void ForwardList::LoadBin(std::istream& in) {
    size_t count; in.read(reinterpret_cast<char*>(&count), sizeof(count));
    for (size_t i = 0; i < count; ++i) {
        size_t len; in.read(reinterpret_cast<char*>(&len), sizeof(len));
        std::string str(len, '\0'); in.read(&str[0], len); PushBack(str);
    }
}
void ForwardList::SaveText(std::ostream& out) const {
    size_t count = 0; Node* curr = head;
    while (curr) { count++; curr = curr->next; }
    out << count << " "; curr = head;
    while (curr) { out << curr->value << " "; curr = curr->next; }
}
void ForwardList::LoadText(std::istream& in) {
    size_t count; in >> count;
    for (size_t i = 0; i < count; ++i) { std::string str; in >> str; PushBack(str); }
}