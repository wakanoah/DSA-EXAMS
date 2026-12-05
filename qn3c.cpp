#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <vector>
 
class AVLTree {
private:
    struct Node {
        int key;
        Node* left;
        Node* right;
        int height;
        explicit Node(int value)
            : key(value), left(nullptr), right(nullptr), height(1) {}
    };
 
    Node* root = nullptr;
 
    static int nodeHeight(const Node* node) {
        return node ? node->height : 0;
    }
 
    static int balanceFactor(const Node* node) {
        return node ? nodeHeight(node->left) - nodeHeight(node->right) : 0;
    }
 
    static void updateHeight(Node* node) {
        node->height = 1 + std::max(nodeHeight(node->left),
                                    nodeHeight(node->right));
    }
 
    // Right rotation for an LL imbalance.
    static Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* middle = x->right;
        x->right = y;
        y->left = middle;
        updateHeight(y);
        updateHeight(x);
        return x;
    }
 
    // Left rotation for an RR imbalance.
    static Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* middle = y->left;
        y->left = x;
        x->right = middle;
        updateHeight(x);
        updateHeight(y);
        return y;
    }
 
    static Node* insertNode(Node* node, int key) {
        if (!node) return new Node(key);
 
        if (key < node->key)
            node->left = insertNode(node->left, key);
        else if (key > node->key)
            node->right = insertNode(node->right, key);
        else
            return node; // ignore duplicate key
 
        updateHeight(node);
        int balance = balanceFactor(node);
 
        // LL: left-heavy, inserted into left child's left subtree.
        if (balance > 1 && key < node->left->key)
            return rotateRight(node);
 
        // RR: right-heavy, inserted into right child's right subtree.
        if (balance < -1 && key > node->right->key)
            return rotateLeft(node);
 
        // LR: left-heavy, inserted into left child's right subtree.
        if (balance > 1 && key > node->left->key) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
 
        // RL: right-heavy, inserted into right child's left subtree.
        if (balance < -1 && key < node->right->key) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
 
        return node;
    }
 
    static bool searchNode(const Node* node, int key) {
        if (!node) return false;
        if (key == node->key) return true;
        if (key < node->key) return searchNode(node->left, key);
        return searchNode(node->right, key);
    }
 
    static void inOrderNode(const Node* node, std::vector<int>& result) {
        if (!node) return;
        inOrderNode(node->left, result);
        result.push_back(node->key);
        inOrderNode(node->right, result);
    }
 
    static void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
 
    static bool validateNode(const Node* node, long long low,
                             long long high, int& actualHeight) {
        if (!node) {
            actualHeight = 0;
            return true;
        }
        if (node->key <= low || node->key >= high) return false;
 
        int leftHeight = 0, rightHeight = 0;
        if (!validateNode(node->left, low, node->key, leftHeight)) return false;
        if (!validateNode(node->right, node->key, high, rightHeight)) return false;
 
        actualHeight = 1 + std::max(leftHeight, rightHeight);
        if (std::abs(leftHeight - rightHeight) > 1) return false;
        return node->height == actualHeight;
    }
 
public:
    AVLTree() = default;
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;
 
    ~AVLTree() { destroy(root); }
 
    void insert(int key) { root = insertNode(root, key); }
 
    bool search(int key) const { return searchNode(root, key); }
 
    std::vector<int> inOrder() const {
        std::vector<int> result;
        inOrderNode(root, result);
        return result;
    }
 
    // Height in levels/nodes. Empty tree = 0; one node = 1.
    int height() const { return nodeHeight(root); }
 
    // Height in edges. Empty tree = -1; one node = 0.
    int heightEdges() const { return height() - 1; }
 
    bool isValidAVL() const {
        int actualHeight = 0;
        return validateNode(root,
                            std::numeric_limits<long long>::min(),
                            std::numeric_limits<long long>::max(),
                            actualHeight);
    }
};
 
int main() {
    AVLTree tree;
    for (int value : {40, 20, 10, 25, 30, 22, 50})
        tree.insert(value);
 
    std::cout << "In-order: ";
    for (int value : tree.inOrder()) std::cout << value << ' ';
    std::cout << "\nHeight in levels: " << tree.height();
    std::cout << "\nHeight in edges: " << tree.heightEdges();
    std::cout << "\nSearch 30: " << (tree.search(30) ? "found" : "not found");
    std::cout << "\nAVL valid: " << (tree.isValidAVL() ? "yes" : "no") << '\n';
    return 0;
}
