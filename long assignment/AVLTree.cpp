#include "AVLTree.hpp"
#include <algorithm> 
#include <iostream>
#include <climits>


using namespace std;

AVLTree::AVLTree() : root(nullptr) {}
AVLTree::~AVLTree() {
    clear(root);
}
void AVLTree::clear(AVLPostNode* node) {
    if (node != nullptr) {
        clear(node->left);    
        clear(node->right);
        delete node;          // Delete this node
    }
}

int AVLTree::getHeight(AVLPostNode* node) {
    if (node == nullptr) return -1;
    return node->height;
}

int AVLTree::getBalance(AVLPostNode* node) {
    if (node == nullptr) return 0;
    return getHeight(node->left) - getHeight(node->right);
}

AVLPostNode* AVLTree::rightRotate(AVLPostNode* y) {
    AVLPostNode* x = y->left;
    AVLPostNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    return x;
}

AVLPostNode* AVLTree::leftRotate(AVLPostNode* x) {
    AVLPostNode* y = x->right;
    AVLPostNode* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    return y;
}

AVLPostNode* AVLTree::insertHelper(AVLPostNode* node, string content, int timestamp) {
    if (node == nullptr) {
        return new AVLPostNode(content, timestamp);
    }
    
    // Timestamps determine the sorting
    if (timestamp < node->timestamp) {
        node->left = insertHelper(node->left, content, timestamp);
    } else {

        node->right = insertHelper(node->right, content, timestamp);
    }
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    int balance = getBalance(node);
    if (balance > 1 && timestamp < node->left->timestamp) {
        return rightRotate(node);
    }
    if (balance < -1 && timestamp > node->right->timestamp) {
        return leftRotate(node);
    }
    if (balance > 1 && timestamp > node->left->timestamp) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (balance < -1 && timestamp < node->right->timestamp) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
}

void AVLTree::insert(string content, int timestamp) {
    root = insertHelper(root, content, timestamp);
}
void AVLTree::printRecentHelper(AVLPostNode* node, int& n) {
    if (node == nullptr) {
        return;
    }
    printRecentHelper(node->right, n);
    if (n == 0) {
        return; 
    }

    cout << node->content << endl;
    
    if (n > 0) {
        n--;
    }
    printRecentHelper(node->left, n);
}

void AVLTree::outputPosts(int N) {
    if (N == -1) {
        N = INT32_MAX;
    }
    int n_copy = N;
    printRecentHelper(root, n_copy);
}
