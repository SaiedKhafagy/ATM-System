#pragma once
#include "Transaction.h"


struct TreeNode {
    Transaction data;
    TreeNode* left;
    TreeNode* right;

    TreeNode(const Transaction& tx)
        : data(tx), left(nullptr), right(nullptr) {
    }
};

class TransactionTree {
private:
    TreeNode* root;

    //(Recursive Helpers)
    TreeNode* insertHelper(TreeNode* node, const Transaction& tx);

    void inOrderHelper(TreeNode* node) const;
    
    void reverseInOrderHelper(TreeNode* node) const;

    void filterGreaterThanHelper(TreeNode* node, int minAmount) const;
    
    void filterRangeHelper(TreeNode* node, int minAmount, int maxAmount) const;
    
    void destroyTree(TreeNode* node);


public:
    TransactionTree();
    ~TransactionTree();

    void insert(const Transaction& tx);

    void printInOrder() const;

    void printReverseInOrder() const;

    void filterGreaterThan(int minAmount) const;

    void filterRange(int minAmount, int maxAmount) const;
};

