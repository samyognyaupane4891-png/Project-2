// File: DepartmentTree.cpp
// Purpose: Implements DepartmentTree validation, traversals, statistics, and memory cleanup.
// Author: Aayush Shrestha (Member C)

#include "DepartmentTree.h"
#include <cctype>
#include <iostream>
#include <queue>

DepartmentTree::DepartmentTree() : root(nullptr) {}

DepartmentTree::~DepartmentTree() {
    clearTree(root);
    root = nullptr;
}

void DepartmentTree::clearTree(DepartmentNode* node) {
    if (node == nullptr) return;
    for (DepartmentNode* child : node->children) {
        clearTree(child);
    }
    delete node;
}

std::string DepartmentTree::trim(const std::string& str) const {
    const std::string ws = " \t\r\n";
    size_t first = str.find_first_not_of(ws);
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(ws);
    return str.substr(first, last - first + 1);
}

std::string DepartmentTree::toUpper(const std::string& str) const {
    std::string upperStr = str;
    for (char& c : upperStr) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    return upperStr;
}

bool DepartmentTree::isEmpty() const {
    return root == nullptr;
}

// Recursively searches the general tree for a matching name (case-insensitive)
DepartmentNode* DepartmentTree::findNode(DepartmentNode* current, const std::string& targetName) const {
    if (current == nullptr) return nullptr;

    if (toUpper(current->name) == toUpper(targetName)) {
        return current;
    }

    for (DepartmentNode* child : current->children) {
        DepartmentNode* found = findNode(child, targetName);
        if (found != nullptr) return found;
    }
    return nullptr;
}

bool DepartmentTree::addDepartment(const std::string& name,
                                   const std::string& parentName,
                                   std::string& errorReason) {
    std::string cleanName = trim(name);
    std::string cleanParent = trim(parentName);

    if (cleanName.empty()) {
        errorReason = "empty department name";
        return false;
    }
    if (cleanParent.empty()) {
        errorReason = "empty parent name";
        return false;
    }

    // M1 FIX 1: While tree is empty, reject any record whose parent is not NONE
    if (root == nullptr) {
        if (toUpper(cleanParent) != "NONE") {
            errorReason = "first valid department must have NONE as parent (unknown parent '" +
                          cleanParent + "')";
            return false;
        }
        root = new DepartmentNode(cleanName, nullptr, 0);
        return true;
    }

    // M1 FIX 2: Report exact reason for rejection
    if (findNode(root, cleanName) != nullptr) {
        errorReason = "duplicate department name '" + cleanName + "'";
        return false;
    }

    if (toUpper(cleanParent) == "NONE") {
        errorReason = "root department already exists (cannot use NONE as parent)";
        return false;
    }

    DepartmentNode* parentNode = findNode(root, cleanParent);
    if (parentNode == nullptr) {
        errorReason = "unknown parent '" + cleanParent + "'";
        return false;
    }

    DepartmentNode* newNode = new DepartmentNode(cleanName, parentNode, parentNode->depth + 1);
    parentNode->children.push_back(newNode);
    return true;
}

bool DepartmentTree::addDepartment(const std::string& name, const std::string& parentName) {
    std::string ignoredReason;
    return addDepartment(name, parentName, ignoredReason);
}

bool DepartmentTree::searchDepartment(const std::string& name) const {
    std::string cleanName = trim(name);
    if (cleanName.empty()) {
        return false;
    }

    DepartmentNode* found = findNode(root, cleanName);
    if (found == nullptr) {
        return false;
    }

    std::cout << "Name: " << found->name << "\n";
    std::cout << "Parent: " << (found->parent ? found->parent->name : "None") << "\n";
    std::cout << "Direct Children: " << found->children.size() << "\n";
    std::cout << "Depth: " << found->depth << "\n";
    return true;
}

void DepartmentTree::printHierarchy(DepartmentNode* node) const {
    if (node == nullptr) return;

    // Indent 4 spaces per depth level
    std::string indent(static_cast<size_t>(node->depth) * 4, ' ');
    std::cout << indent << node->name << "\n";

    for (DepartmentNode* child : node->children) {
        printHierarchy(child);
    }
}

void DepartmentTree::displayHierarchy() const {
    if (isEmpty()) {
        std::cout << "No departments are loaded.\n";
        return;
    }
    printHierarchy(root);
}

void DepartmentTree::printPreorder(DepartmentNode* node) const {
    if (node == nullptr) return;

    std::cout << node->name << "\n"; // No indentation for traversal sequence

    for (DepartmentNode* child : node->children) {
        printPreorder(child);
    }
}

void DepartmentTree::displayPreorder() const {
    if (isEmpty()) {
        std::cout << "No departments are loaded.\n";
        return;
    }
    std::cout << "\nPreorder Traversal Sequence:\n";
    printPreorder(root);
}

// TREE-7: Postorder traversal (children in insertion order, then current node)
void DepartmentTree::printPostorder(DepartmentNode* node) const {
    if (node == nullptr) return;

    for (DepartmentNode* child : node->children) {
        printPostorder(child);
    }
    std::cout << node->name << "\n"; // No indentation for traversal sequence
}

void DepartmentTree::displayPostorder() const {
    if (isEmpty()) {
        std::cout << "No departments are loaded.\n";
        return;
    }
    std::cout << "\nPostorder Traversal Sequence:\n";
    printPostorder(root);
}

// TREE-7: Level-order traversal using std::queue, visiting siblings in insertion order
void DepartmentTree::displayLevelOrder() const {
    if (isEmpty()) {
        std::cout << "No departments are loaded.\n";
        return;
    }

    std::cout << "\nLevel-Order Traversal Sequence:\n";
    std::queue<DepartmentNode*> q;
    q.push(root);

    while (!q.empty()) {
        DepartmentNode* current = q.front();
        q.pop();

        std::cout << current->name << "\n"; // No indentation for traversal sequence

        for (DepartmentNode* child : current->children) {
            q.push(child);
        }
    }
}

void DepartmentTree::computeStats(DepartmentNode* node,
                                  int& totalCount,
                                  int& leafCount,
                                  int& maxDepth) const {
    if (node == nullptr) return;

    totalCount++;
    if (node->depth > maxDepth) {
        maxDepth = node->depth;
    }
    if (node->children.empty()) {
        leafCount++;
    }

    for (DepartmentNode* child : node->children) {
        computeStats(child, totalCount, leafCount, maxDepth);
    }
}

// TREE-8: Displays total departments, leaf count, and tree height
void DepartmentTree::displayStatistics() const {
    if (isEmpty()) {
        std::cout << "No departments are loaded.\n";
        std::cout << "Total departments: 0\n";
        std::cout << "Leaf departments: 0\n";
        std::cout << "Tree height: N/A\n";
        return;
    }

    int totalCount = 0;
    int leafCount = 0;
    int maxDepth = 0;
    computeStats(root, totalCount, leafCount, maxDepth);

    std::cout << "\n--- Department Statistics ---\n";
    std::cout << "Total departments: " << totalCount << "\n";
    std::cout << "Leaf departments: " << leafCount << "\n";
    std::cout << "Tree height: " << maxDepth << "\n";
}