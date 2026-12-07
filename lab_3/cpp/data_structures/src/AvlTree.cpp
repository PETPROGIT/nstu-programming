#include "AvlTree.h"
#include <algorithm>
#include <utility>

int AvlTree::Height(Node* node) const { return node ? node->height : 0; }
int AvlTree::BalanceFactor(Node* node) const { return node ? Height(node->left) - Height(node->right) : 0; }
void AvlTree::UpdateHeight(Node* node) { node->height = 1 + std::max(Height(node->left), Height(node->right)); }
AvlTree::Node* AvlTree::RotateRight(Node* y) {
    Node* x = y->left; Node* subtree = x->right; x->right = y; y->left = subtree;
    UpdateHeight(y); UpdateHeight(x); return x;
}
AvlTree::Node* AvlTree::RotateLeft(Node* x) {
    Node* y = x->right; Node* subtree = y->left; y->left = x; x->right = subtree;
    UpdateHeight(x); UpdateHeight(y); return y;
}
AvlTree::Node* AvlTree::Balance(Node* node) {
    if (!node) return node;
    UpdateHeight(node);
    int balance = BalanceFactor(node);
    if (balance > 1) {
        if (BalanceFactor(node->left) < 0) node->left = RotateLeft(node->left);
        return RotateRight(node);
    }
    if (balance < -1) {
        if (BalanceFactor(node->right) > 0) node->right = RotateRight(node->right);
        return RotateLeft(node);
    }
    return node;
}
AvlTree::Node* AvlTree::InsertNode(Node* node, int value) {
    if (!node) return new Node(value);
    if (value < node->value) node->left = InsertNode(node->left, value);
    else if (value > node->value) node->right = InsertNode(node->right, value);
    else return node;
    return Balance(node);
}
AvlTree::Node* AvlTree::Minimum(Node* node) { while (node->left) node = node->left; return node; }
AvlTree::Node* AvlTree::RemoveNode(Node* node, int value) {
    if (!node) return nullptr;
    if (value < node->value) node->left = RemoveNode(node->left, value);
    else if (value > node->value) node->right = RemoveNode(node->right, value);
    else {
        if (!node->left || !node->right) {
            Node* temp = node->left ? node->left : node->right; delete node; return temp;
        }
        const Node* temp = Minimum(node->right);
        node->value = temp->value; node->right = RemoveNode(node->right, temp->value);
    }
    return Balance(node);
}
void AvlTree::ReadPreOrder(Node* node) const {
    if (!node) return;
    std::cout << node->value << ' '; ReadPreOrder(node->left); ReadPreOrder(node->right);
}
AvlTree::Node* AvlTree::CopyTree(Node* node) {
    if (!node) return nullptr;
    Node* newNode = new Node(node->value); newNode->height = node->height;
    newNode->left = CopyTree(node->left); newNode->right = CopyTree(node->right); return newNode;
}
void AvlTree::DestroyTree(Node* node) {
    if (!node) return;
    DestroyTree(node->left); DestroyTree(node->right); delete node;
}
void AvlTree::SaveNodeBin(Node* node, std::ostream& out) const {
    bool hasNode = (node != nullptr); out.write(reinterpret_cast<const char*>(&hasNode), sizeof(hasNode));
    if (hasNode) {
        out.write(reinterpret_cast<const char*>(&node->value), sizeof(node->value));
        SaveNodeBin(node->left, out); SaveNodeBin(node->right, out);
    }
}
AvlTree::Node* AvlTree::LoadNodeBin(std::istream& in) {
    bool hasNode; in.read(reinterpret_cast<char*>(&hasNode), sizeof(hasNode));
    if (!hasNode) return nullptr;
    int val; in.read(reinterpret_cast<char*>(&val), sizeof(val));
    Node* node = new Node(val); node->left = LoadNodeBin(in); node->right = LoadNodeBin(in);
    node->height = 1 + std::max(Height(node->left), Height(node->right)); return node;
}
void AvlTree::SaveNodeText(Node* node, std::ostream& out) const {
    if (!node) { out << "# "; return; }
    out << node->value << " "; SaveNodeText(node->left, out); SaveNodeText(node->right, out);
}
AvlTree::Node* AvlTree::LoadNodeText(std::istream& in) {
    std::string token; in >> token;
    if (token == "#") return nullptr;
    Node* node = new Node(std::stoi(token));
    node->left = LoadNodeText(in); node->right = LoadNodeText(in);
    node->height = 1 + std::max(Height(node->left), Height(node->right)); return node;
}
AvlTree::AvlTree() : root(nullptr) {}
AvlTree::AvlTree(const AvlTree& other) : root(nullptr) { root = CopyTree(other.root); }
void AvlTree::Swap(AvlTree& other) { std::swap(root, other.root); }
AvlTree& AvlTree::operator=(AvlTree other) { Swap(other); return *this; }
AvlTree::~AvlTree() { DestroyTree(root); }
void AvlTree::Insert(int value) { root = InsertNode(root, value); }
bool AvlTree::Find(int value) const {
    Node* curr = root;
    while (curr) {
        if (curr->value == value) return true;
        curr = value < curr->value ? curr->left : curr->right;
    }
    return false;
}
int AvlTree::Remove(int value) { root = RemoveNode(root, value); return value; }
void AvlTree::Read() const { ReadPreOrder(root); std::cout << std::endl; }
void AvlTree::SaveBin(std::ostream& out) const { SaveNodeBin(root, out); }
void AvlTree::LoadBin(std::istream& in) { DestroyTree(root); root = LoadNodeBin(in); }
void AvlTree::SaveText(std::ostream& out) const { SaveNodeText(root, out); }
void AvlTree::LoadText(std::istream& in) { DestroyTree(root); root = LoadNodeText(in); }