#ifndef BST_H
#define BST_H

#include <vector>

template<typename T>
class BST {
private:
    struct TreeNode {
        T data;
        TreeNode* left;
        TreeNode* right;
        TreeNode(const T& value) : data(value), left(nullptr), right(nullptr) {}
    };

    TreeNode* root;

    void insertHelper(TreeNode*& node, const T& value);
    void inOrderTraversalHelper(TreeNode* node, std::vector<T>& result);
    void destroyTree(TreeNode* node);
    TreeNode* copyTree(TreeNode* node);

public:
    BST();                                // Constructor
    ~BST();                               // Destructor
    BST(const BST& other);                // Copy Constructor
    BST& operator=(const BST& other);     // Copy Assignment
    BST(BST&& other) noexcept;            // Move Constructor
    BST& operator=(BST&& other) noexcept; // Move Assignment

    void insert(const T& value);
    std::vector<T> inOrderTraversal();    // Correct traversal
};

#endif
