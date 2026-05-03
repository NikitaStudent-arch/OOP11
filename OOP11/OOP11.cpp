#include <iostream>
using namespace std;

template <class T>
class Node {
public:
    T value;
    Node<T>* left;
    Node<T>* right;
    Node(T value) : value{ value }, left{ nullptr }, right{ nullptr } {}
};

template<class T>
class Tree {
private:
    Node<T>* root;
    Node<T>* insert_recursive_assistant(Node<T>* root, T value) {
        if (root == nullptr) return new Node<T>(value);
        if (value < root->value) root->left = insert_recursive_assistant(root->left, value);
        else root->right = insert_recursive_assistant(root->right, value);
        return root;
    }
    void print_recursive_max_min_assistant(Node<T>* root) {
        if (root == nullptr) return;
        print_recursive_max_min_assistant(root->right);
        cout << root->value << '\t';
        print_recursive_max_min_assistant(root->left);
    }
    void print_recursive_min_max_assistant(Node<T>* root) {
        if (root == nullptr) return;
        print_recursive_max_min_assistant(root->left);
        cout << root->value << '\t';
        print_recursive_max_min_assistant(root->right);
    }
    bool search_assistant(Node<T>* node, const T& value) const {
        if (!node) return false;
        if (value == node->data) return true;
        if (value < node->data) return search_assistant(node->left, value);
        else return search_assistant(node->right, value);
    }
public:
    Tree() : root{ nullptr } {}
    void insert_recursive(T value) {
        root = insert_recursive_assistant(root, value);
    }
    void insert_cyclically(T value) {
        Node<T>* newNode = new Node<T>(value);
        if (root == nullptr) {
            root = newNode;
            return;
        }
        Node<T>* current = root;
        Node<T>* previous = nullptr;
        while (current != nullptr) {
            previous = current;
            if (value < current->value) current = current->left;
            else current = current->right;
        }
        if (value < previous->value) previous->left = newNode;
        else previous->right = newNode;
    }
    void print_recursive_max_min() {
        print_recursive_max_min_assistant(root);
    }
    void print_recursive_min_max() {
        print_recursive_min_max_assistant(root);
    }
    bool search(const T& value) {
        return search_assistant(root, value);
    }
};

int main()
{
    Tree<int>* tree = new Tree<int>();
    tree->insert_recursive(8);
    tree->insert_recursive(10);
    tree->insert_recursive(3);
    tree->insert_recursive(7);
    tree->insert_recursive(6);
    tree->insert_recursive(1);
    tree->insert_recursive(4);
    tree->insert_recursive(13);
    tree->insert_recursive(14);
    tree->print_recursive_max_min();
    cout << endl;
    tree->print_recursive_min_max();

    return 0;
}