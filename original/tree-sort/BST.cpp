#include "BST.h"

// Constructor
template<typename T>
BST<T>::BST() : root(nullptr) {}

// Destructor
template<typename T>
BST<T>::~BST() {
    destroyTree(root);
}

// Copy Constructor
template<typename T>
BST<T>::BST(const BST& other) {
    root = copyTree(other.root);
}

// Copy Assignment
template<typename T>
BST<T>& BST<T>::operator=(const BST& other) {
    if (this != &other) {
        destroyTree(root);
        root = copyTree(other.root);
    }
    return *this;
}

// Move Constructor
template<typename T>
BST<T>::BST(BST&& other) noexcept {
    root = other.root;
    other.root = nullptr;
}

// Move Assignment
template<typename T>
BST<T>& BST<T>::operator=(BST&& other) noexcept {
    if (this != &other) {
        destroyTree(root);
        root = other.root;
        other.root = nullptr;
    }
    return *this;
}

// Insert Public
template<typename T>
void BST<T>::insert(const T& value) {
    insertHelper(root, value);
}

// Insert Helper
template<typename T>
void BST<T>::insertHelper(TreeNode*& node, const T& value) {
    if (!node) {
        node = new TreeNode(value);
    } else if (value < node->data) {
        insertHelper(node->left, value);
    } else {
        insertHelper(node->right, value);
    }
}

// In-order Traversal Public
template<typename T>
std::vector<T> BST<T>::inOrderTraversal() {
    std::vector<T> result;
    inOrderTraversalHelper(root, result);
    return result;
}

// In-order Helper
template<typename T>
void BST<T>::inOrderTraversalHelper(TreeNode* node, std::vector<T>& result) {
    if (node) {
        inOrderTraversalHelper(node->left, result);
        result.push_back(node->data);
        inOrderTraversalHelper(node->right, result);
    }
}

// Destroy Tree
template<typename T>
void BST<T>::destroyTree(TreeNode* node) {
    if (node) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

// Copy Tree
template<typename T>
typename BST<T>::TreeNode* BST<T>::copyTree(TreeNode* node) {
    if (!node) return nullptr;
    TreeNode* newNode = new TreeNode(node->data);
    newNode->left = copyTree(node->left);
    newNode->right = copyTree(node->right);
    return newNode;
}

// Explicit instantiation for int
template class BST<int>;
