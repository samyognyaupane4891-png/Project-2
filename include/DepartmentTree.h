// File: DepartmentTree.h
// Purpose: Defines the DepartmentNode struct and general (N-ary) DepartmentTree class
//          supporting file loading, search, hierarchy display, preorder/postorder/level-order
//          traversals, statistics, and destructor cleanup.
// Author: Aayush Shrestha (Member C)

#ifndef DEPARTMENTTREE_H
#define DEPARTMENTTREE_H

#include <string>
#include <vector>

// Represents a single department in the general tree
struct DepartmentNode {
    std::string name;
    DepartmentNode* parent;
    std::vector<DepartmentNode*> children;
    int depth;

    DepartmentNode(std::string n, DepartmentNode* p, int d)
        : name(n), parent(p), depth(d) {}
};

class DepartmentTree {
private:
    DepartmentNode* root;

    std::string trim(const std::string& str) const;
    std::string toUpper(const std::string& str) const;
    DepartmentNode* findNode(DepartmentNode* current, const std::string& targetName) const;

    void printHierarchy(DepartmentNode* node) const;
    void printPreorder(DepartmentNode* node) const;
    void printPostorder(DepartmentNode* node) const;
    void computeStats(DepartmentNode* node, int& totalCount, int& leafCount, int& maxDepth) const;
    void clearTree(DepartmentNode* node); // For memory management (NFR-11)

public:
    DepartmentTree();
    ~DepartmentTree();

    // Prevent shallow copies that could cause double-free errors
    DepartmentTree(const DepartmentTree&) = delete;
    DepartmentTree& operator=(const DepartmentTree&) = delete;

    bool isEmpty() const;

    // Inserts a department and sets errorReason if validation fails
    bool addDepartment(const std::string& name, const std::string& parentName, std::string& errorReason);
    bool addDepartment(const std::string& name, const std::string& parentName);

    bool searchDepartment(const std::string& name) const;

    void displayHierarchy() const;
    void displayPreorder() const;
    void displayPostorder() const;
    void displayLevelOrder() const;
    void displayStatistics() const;
};

#endif