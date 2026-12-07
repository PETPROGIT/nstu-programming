#pragma once
#include <string>
#include <iostream>
class Queue {
private:
    struct Node {
        std::string value;
        Node* next;
        Node(const std::string& val, Node* n) : value(val), next(n) {}
    };
    Node* head;
    Node* tail;
public:
    Queue();
    Queue(const Queue& other);
    Queue& operator=(Queue other);
    ~Queue();
    void Swap(Queue& other);
    void Push(const std::string& value);
    std::string Pop();
    void Read() const;
    void SaveBin(std::ostream& out) const;
    void LoadBin(std::istream& in);
    void SaveText(std::ostream& out) const;
    void LoadText(std::istream& in);
};