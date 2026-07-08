#ifndef AVLTREE_HPP
#define AVLTREE_HPP

#include <string>
#include <iostream>
struct AVLPostNode {
    std::string content;
    int timestamp;
    AVLPostNode* left;
    AVLPostNode* right;
    int height;
    AVLPostNode(std::string postContent, int ts)
        : content(postContent), timestamp(ts), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
private:
    AVLPostNode* root;
    int getHeight(AVLPostNode* node);
    int getBalance(AVLPostNode* node);
    AVLPostNode* rightRotate(AVLPostNode* y);
    AVLPostNode* leftRotate(AVLPostNode* x);
    AVLPostNode* insertHelper(AVLPostNode* node, std::string content, int timestamp);
    void printRecentHelper(AVLPostNode* node, int& n);
    void clear(AVLPostNode* node);

public:
    AVLTree();
    ~AVLTree(); 
    void insert(std::string content, int timestamp);
    void outputPosts(int N);
};

#endif
