// File: HashTable.h
// Purpose: Custom separate-chaining hash table for facilities plus name/category searches and category report.
// Author: Samyog Nyaupane (Member A)

#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include "Facility.h"
#include <cstddef>
#include <string>
#include <vector>

class HashTable {
public:
    static constexpr std::size_t DEFAULT_CAPACITY = 50;

private:
    std::size_t capacity;
    std::size_t entryCount;
    std::size_t collisionCount;
    std::vector<std::vector<Facility>> buckets;
    std::vector<Facility> orderedFacilities; // Preserves file order for display, scans, and report

    std::size_t hashFunction(const std::string& upperId) const;

public:
    explicit HashTable(std::size_t tableCapacity = DEFAULT_CAPACITY);

    bool insert(const Facility& facility);
    const Facility* findById(const std::string& rawId) const;
    void displayAll() const;

    // Final Submission Member A features:
    void searchByName(const std::string& rawName) const;
    void searchByCategory(const std::string& rawCategory) const;
    void displayCategoryReport() const;

    std::size_t getCapacity() const;
    std::size_t getEntryCount() const;
    std::size_t getCollisionCount() const;
};

#endif // HASH_TABLE_H