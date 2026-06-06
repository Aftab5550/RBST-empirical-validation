#ifndef BST_H
#define BST_H

template <typename T>
struct BSTNode {
    T key;
    BSTNode* left;
    BSTNode* right;

    BSTNode(T k) : key(k), left(nullptr), right(nullptr) {}
};

template <typename T>
class BST {
private:
    BSTNode<T>* root;

    BSTNode<T>* insert(BSTNode<T>* node, T key) {
        if (!node) return new BSTNode<T>(key);

        if (key < node->key) {
            node->left = insert(node->left, key);
        } else {
            node->right = insert(node->right, key);
        }
        return node;
    }

    BSTNode<T>* findMin(BSTNode<T>* node) {
        while (node->left) node = node->left;
        return node;
    }

    BSTNode<T>* deleteNode(BSTNode<T>* node, T key) {
        if (!node) return nullptr;

        if (key < node->key) {
            node->left = deleteNode(node->left, key);
        } else if (key > node->key) {
            node->right = deleteNode(node->right, key);
        } else {
            if (!node->left) {
                BSTNode<T>* temp = node->right;
                delete node;
                return temp;
            } else if (!node->right) {
                BSTNode<T>* temp = node->left;
                delete node;
                return temp;
            }
            BSTNode<T>* temp = findMin(node->right);
            node->key = temp->key;
            node->right = deleteNode(node->right, temp->key);
        }
        return node;
    }

    long long calculateIPL(BSTNode<T>* node, int depth) {
        if (!node) return 0;
        return depth + calculateIPL(node->left, depth + 1) + calculateIPL(node->right, depth + 1);
    }

    void clear(BSTNode<T>* node) {
        if (node) {
            clear(node->left);
            clear(node->right);
            delete node;
        }
    }

public:
    BST() : root(nullptr) {}

    ~BST() {
        clear(root);
    }

    void insert(T key) {
        root = insert(root, key);
    }

    void remove(T key) {
        root = deleteNode(root, key);
    }

    long long getIPL() {
        return calculateIPL(root, 0);
    }
};

#endif