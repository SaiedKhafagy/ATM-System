#include "TransactionTree.h"
#include <iostream>

using namespace std;

// 1. Constructor & Destructor
TransactionTree::TransactionTree() : root(nullptr) {}

TransactionTree::~TransactionTree() {
    destroyTree(root);
}

void TransactionTree::destroyTree(TreeNode* node) {
    if (node == nullptr) return;
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

// 2. Insert Helper & Insert
TreeNode* TransactionTree::insertHelper(TreeNode* node, const Transaction& tx) {
    if (node == nullptr) {
        return new TreeNode(tx);
    }
    if (tx.amount < node->data.amount) {
        node->left = insertHelper(node->left, tx);
    }
    else {
        node->right = insertHelper(node->right, tx);
    }
    return node;
}

void TransactionTree::insert(const Transaction& tx) {
    root = insertHelper(root, tx);
}

// 3. In-Order Traversal (L D R)
void TransactionTree::inOrderHelper(TreeNode* node) const {
    if (node == nullptr) return;
    inOrderHelper(node->left);
    cout << "Type: " << node->data.type
        << " | Amount: " << node->data.amount << "$"
        << " | Date: " << node->data.date << "\n";
    inOrderHelper(node->right);
}

void TransactionTree::printInOrder() const {
    if (root == nullptr) {
        cout << "No transactions available.\n";
        return;
    }
    inOrderHelper(root);
}

// Reverse In-Order Traversal
void TransactionTree::reverseInOrderHelper(TreeNode* node) const {
    if (node == nullptr) return;

    reverseInOrderHelper(node->right);
    cout << "Type: " << node->data.type
        << " | Amount: " << node->data.amount << "$"
        << " | Date: " << node->data.date << "\n";
    reverseInOrderHelper(node->left);
}

void TransactionTree::printReverseInOrder() const {
    if (root == nullptr) {
        cout << "No transactions available.\n";
        return;
    }
    reverseInOrderHelper(root);
}

// 4. Filter Greater Than
void TransactionTree::filterGreaterThanHelper(TreeNode* node, int minAmount) const {
    if (node == nullptr) return;

    if (node->data.amount >= minAmount) {
        filterGreaterThanHelper(node->left, minAmount);
        cout << "Type: " << node->data.type
            << " | Amount: " << node->data.amount << "$"
            << " | Date: " << node->data.date << "\n";
        filterGreaterThanHelper(node->right, minAmount);
    }
    else {
        filterGreaterThanHelper(node->right, minAmount);
    }
}

void TransactionTree::filterGreaterThan(int minAmount) const {
    cout << "--- Transactions >= " << minAmount << "$ ---\n";
    filterGreaterThanHelper(root, minAmount);
}

// 5. Filter Range
void TransactionTree::filterRangeHelper(TreeNode* node, int minAmount, int maxAmount) const {
    if (node == nullptr) return;

    if (node->data.amount > minAmount) {
        filterRangeHelper(node->left, minAmount, maxAmount);
    }

    if (node->data.amount >= minAmount && node->data.amount <= maxAmount) {
        cout << "Type: " << node->data.type
            << " | Amount: " << node->data.amount << "$"
            << " | Date: " << node->data.date << "\n";
    }

    if (node->data.amount < maxAmount) {
        filterRangeHelper(node->right, minAmount, maxAmount);
    }
}

void TransactionTree::filterRange(int minAmount, int maxAmount) const {
    cout << "--- Transactions between " << minAmount << "$ and " << maxAmount << "$ ---\n";
    filterRangeHelper(root, minAmount, maxAmount);
}