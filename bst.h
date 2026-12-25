// Unbalanced binary search tree with its own copy and move operations.
#ifndef BST_H
#define BST_H

#include <utility>
#include <vector>

template <typename T>
class BST {
    struct TreeNode {
        T data;
        TreeNode* left = nullptr;
        TreeNode* right = nullptr;
        explicit TreeNode(const T& value) : data(value) {}
    };
    TreeNode* root = nullptr;

    static void visit(const TreeNode* node, std::vector<T>& result) {
        if (!node) return;
        visit(node->left, result);
        result.push_back(node->data);
        visit(node->right, result);
    }
    static void destroy(TreeNode* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
    static TreeNode* copy(const TreeNode* node) {
        if (!node) return nullptr;
        TreeNode* result = new TreeNode(node->data);
        result->left = copy(node->left);
        result->right = copy(node->right);
        return result;
    }

public:
    BST() = default;
    ~BST() { destroy(root); }
    BST(const BST& other) : root(copy(other.root)) {}
    BST(BST&& other) noexcept : root(std::exchange(other.root, nullptr)) {}
    BST& operator=(BST other) noexcept {  // handles copy and move assignment
        std::swap(root, other.root);
        return *this;
    }

    void insert(const T& value) {
        TreeNode** place = &root;
        while (*place) place = value < (*place)->data ? &(*place)->left : &(*place)->right;
        *place = new TreeNode(value);
    }

    std::vector<T> inOrder() const {
        std::vector<T> result;
        visit(root, result);
        return result;
    }
};

template <typename T>
std::vector<T> treeSort(const std::vector<T>& values) {
    BST<T> tree;
    for (const T& value : values) tree.insert(value);
    return tree.inOrder();
}

#endif
