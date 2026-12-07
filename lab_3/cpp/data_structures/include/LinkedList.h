#pragma once
#include <string>
#include <iostream>
class LinkedList {
private:
    struct Node {
        std::string value;
        Node* next;
        Node* prev;
        Node(const std::string& val, Node* n, Node* p) : value(val), next(n), prev(p) {}
    };
    Node* head;
    Node* tail;
public:
    LinkedList();
    LinkedList(const LinkedList& other);
    LinkedList& operator=(LinkedList other);
    ~LinkedList();
    void Swap(LinkedList& other);
    void PushFront(const std::string& value);
    void PushBack(const std::string& value);
    void InsertBefore(const std::string& before_value, const std::string& value);
    void InsertAfter(const std::string& after_value, const std::string& value);
    std::string PopFront();
    std::string PopBack();
    std::string RemoveBefore(const std::string& before_value);
    std::string RemoveAfter(const std::string& after_value);
    std::string Remove(const std::string& value);
    bool Find(const std::string& value) const;
    void Read() const;
    void ReadReverse() const;
    void SaveBin(std::ostream& out) const;
    void LoadBin(std::istream& in);
    void SaveText(std::ostream& out) const;
    void LoadText(std::istream& in);
};