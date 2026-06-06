#ifndef RBST_H
#define RBST_H

#include <iostream>
#include <cstdlib>

template <typename T>
struct Node {
    T key;
    int size;
    Node* left;
    Node* right;

    Node(T k) : key(k), size(1), left(nullptr), right(nullptr) {}
};

template <typename T>
class RBST {
private:
    Node<T>* root;

    int getSize(Node<T>* node) {
        return node ? node->size : 0;
    }

    void updateSize(Node<T>* node) {
        if (node) {
            node->size = 1 + getSize(node->left) + getSize(node->right);
        }
    }

    Node<T>* rightRotate(Node<T>* y) {
        Node<T>* x = y->left;
        y->left = x->right;
        x->right = y;
        updateSize(y);
        updateSize(x);
        return x;
    }

    Node<T>* leftRotate(Node<T>* x) {
        Node<T>* y = x->right;
        x->right = y->left;
        y->left = x;
        updateSize(x);
        updateSize(y);
        return y;
    }

    Node<T>* insertRoot(Node<T>* node, T key) {
        if (!node) return new Node<T>(key);

        if (key < node->key) {
            node->left = insertRoot(node->left, key);
            return rightRotate(node);
        } else {
            node->right = insertRoot(node->right, key);
            return leftRotate(node);
        }
    }

    Node<T>* insertRandom(Node<T>* node, T key) {
        if (!node) return new Node<T>(key);

        int random_val = rand() % (node->size + 1);
        if (random_val == 0) {
            return insertRoot(node, key);
        }

        if (key < node->key) {
            node->left = insertRandom(node->left, key);
        } else {
            node->right = insertRandom(node->right, key);
        }
        updateSize(node);
        return node;
    }

    Node<T>* join(Node<T>* left_tree, Node<T>* right_tree) {
        if (!left_tree) return right_tree;
        if (!right_tree) return left_tree;

        int total_size = left_tree->size + right_tree->size;
        int random_val = rand() % total_size;

        if (random_val < left_tree->size) {
            left_tree->right = join(left_tree->right, right_tree);
            updateSize(left_tree);
            return left_tree;
        } else {
            right_tree->left = join(left_tree, right_tree->left);
            updateSize(right_tree);
            return right_tree;
        }
    }

    Node<T>* deleteRandom(Node<T>* node, T key) {
        if (!node) return nullptr;

        if (key < node->key) {
            node->left = deleteRandom(node->left, key);
        } else if (key > node->key) {
            node->right = deleteRandom(node->right, key);
        } else {
            Node<T>* temp = join(node->left, node->right);
            delete node;
            return temp;
        }
        updateSize(node);
        return node;
    }

    long long calculateIPL(Node<T>* node, int depth) {
        if (!node) return 0;
        return depth + calculateIPL(node->left, depth + 1) + calculateIPL(node->right, depth + 1);
    }

    void clear(Node<T>* node) {
        if (node) {
            clear(node->left);
            clear(node->right);
            delete node;
        }
    }

public:
    RBST() : root(nullptr) {}

    ~RBST() {
        clear(root);
    }

    void insert(T key) {
        root = insertRandom(root, key);
    }

    void remove(T key) {
        root = deleteRandom(root, key);
    }

    long long getIPL() {
        return calculateIPL(root, 0);
    }
};

#endif