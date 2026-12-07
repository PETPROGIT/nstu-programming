#pragma once
#include <string>
#include <iostream>
class Stack {
private:
    struct Node {
        std::string value;
        Node* next;
        Node(const std::string& val, Node* n) : value(val), next(n) {}
    };
    Node* top;
public:
    Stack();
    Stack(const Stack& other);
    Stack& operator=(Stack other);
    ~Stack();
    void Swap(Stack& other);
    void Push(const std::string& value);
    std::string Pop();
    void Read() const;
    void SaveBin(std::ostream& out) const;
    void LoadBin(std::istream& in);
    void SaveText(std::ostream& out) const;
    void LoadText(std::istream& in);
};