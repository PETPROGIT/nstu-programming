#pragma once
#include <iostream>
class AvlTree {
private:
    struct Node {
        int value;
        int height;
        Node* left;
        Node* right;
        explicit Node(int val) : value(val), height(1), left(nullptr), right(nullptr) {}
    };
    Node* root;
    int Height(Node* node) const;
    int BalanceFactor(Node* node) const;
    void UpdateHeight(Node* node);
    Node* RotateRight(Node* y);
    Node* RotateLeft(Node* x);
    Node* Balance(Node* node);
    Node* InsertNode(Node* node, int value);
    Node* Minimum(Node* node);
    Node* RemoveNode(Node* node, int value);
    void ReadPreOrder(Node* node) const;
    Node* CopyTree(Node* node);
    void DestroyTree(Node* node);
    void SaveNodeBin(Node* node, std::ostream& out) const;
    Node* LoadNodeBin(std::istream& in);
    void SaveNodeText(Node* node, std::ostream& out) const;
    Node* LoadNodeText(std::istream& in);
public:
    AvlTree();
    AvlTree(const AvlTree& other);
    AvlTree& operator=(AvlTree other);
    ~AvlTree();
    void Swap(AvlTree& other);
    void Insert(int value);
    bool Find(int value) const;
    int Remove(int value);
    void Read() const;
    void SaveBin(std::ostream& out) const;
    void LoadBin(std::istream& in);
    void SaveText(std::ostream& out) const;
    void LoadText(std::istream& in);
};