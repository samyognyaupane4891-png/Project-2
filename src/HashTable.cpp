// File: HashTable.cpp
// Purpose: Implements custom separate-chaining HashTable, searches, and facility category report.
// Author: Samyog Nyaupane (Member A)

#include "HashTable.h"
#include <cctype>
#include <iomanip>
#include <iostream>

namespace {
std::string trimStr(const std::string& s) {
    const std::string ws = " \t\r\n";
    std::size_t start = s.find_first_not_of(ws);
    if (start == std::string::npos) return "";
    std::size_t end = s.find_last_not_of(ws);
    return s.substr(start, end - start + 1);
}

std::string toUpperStr(const std::string& s) {
    std::string out = s;
    for (char& ch : out) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return out;
}
} // namespace

HashTable::HashTable(std::size_t tableCapacity)
    : capacity(tableCapacity == 0 ? DEFAULT_CAPACITY : tableCapacity),
      entryCount(0),
      collisionCount(0),
      buckets(capacity) {}

// Custom string hash function: base-31 polynomial rolling hash of uppercase ID mod capacity.
std::size_t HashTable::hashFunction(const std::string& upperId) const {
    std::size_t hashValue = 0;
    for (char ch : upperId) {
        hashValue = (hashValue * 31) + static_cast<unsigned char>(ch);
    }
    return hashValue % capacity;
}

bool HashTable::insert(const Facility& facility) {
    std::string normalizedId = toUpperStr(trimStr(facility.getId()));
    std::size_t index = hashFunction(normalizedId);

    // Reject duplicate IDs case-insensitively; duplicates do not increment collisionCount.
    for (const Facility& existing : buckets[index]) {
        if (existing.getId() == normalizedId) {
            return false;
        }
    }

    // Collision = accepted insertion into a bucket that already has at least one entry.
    if (!buckets[index].empty()) {
        ++collisionCount;
    }

    buckets[index].push_back(facility);
    orderedFacilities.push_back(facility);
    ++entryCount;
    return true;
}

const Facility* HashTable::findById(const std::string& rawId) const {
    std::string normalizedId = toUpperStr(trimStr(rawId));
    std::size_t index = hashFunction(normalizedId);

    for (const Facility& item : buckets[index]) {
        if (item.getId() == normalizedId) {
            return &item;
        }
    }
    return nullptr;
}

void HashTable::displayAll() const {
    if (orderedFacilities.empty()) {
        std::cout << "No facilities are loaded.\n";
        std::cout << "Total facilities: 0\n";
        return;
    }
    for (const Facility& item : orderedFacilities) {
        item.display();
    }
    std::cout << "Total facilities: " << orderedFacilities.size() << "\n";
}

// FAC-4: Exact complete-name search ignoring case and outer whitespace, in file order.
void HashTable::searchByName(const std::string& rawName) const {
    std::string cleaned = trimStr(rawName);
    if (cleaned.empty()) {
        std::cout << "Error: Facility name cannot be blank.\n";
        return;
    }

    std::string target = toUpperStr(cleaned);
    std::size_t matches = 0;

    for (const Facility& item : orderedFacilities) {
        if (toUpperStr(item.getName()) == target) {
            item.display();
            ++matches;
        }
    }

    if (matches == 0) {
        std::cout << "No facilities found with name: " << cleaned << "\n";
    }
    std::cout << "Matches: " << matches << "\n";
}

// FAC-5: Exact complete-category search ignoring case and outer whitespace, in file order.
void HashTable::searchByCategory(const std::string& rawCategory) const {
    std::string cleaned = trimStr(rawCategory);
    if (cleaned.empty()) {
        std::cout << "Error: Facility category cannot be blank.\n";
        return;
    }

    std::string target = toUpperStr(cleaned);
    std::size_t matches = 0;

    for (const Facility& item : orderedFacilities) {
        if (toUpperStr(item.getCategory()) == target) {
            item.display();
            ++matches;
        }
    }

    if (matches == 0) {
        std::cout << "No facilities found in category: " << cleaned << "\n";
    }
    std::cout << "Matches: " << matches << "\n";
}

// RPT-1: Category counts and one-decimal percentages, grouped case-insensitively
// while preserving the spelling from the first accepted record.
void HashTable::displayCategoryReport() const {
    if (orderedFacilities.empty()) {
        std::cout << "No facilities are available.\n";
        std::cout << "Total: 0\n";
        return;
    }

    struct CategoryStat {
        std::string displayName;
        std::string upperName;
        std::size_t count;
    };

    std::vector<CategoryStat> stats;
    for (const Facility& item : orderedFacilities) {
        std::string upperCat = toUpperStr(item.getCategory());
        bool found = false;
        for (CategoryStat& stat : stats) {
            if (stat.upperName == upperCat) {
                ++stat.count;
                found = true;
                break;
            }
        }
        if (!found) {
            stats.push_back({item.getCategory(), upperCat, 1});
        }
    }

    const std::size_t total = orderedFacilities.size();
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "\n--- Facility Category Report ---\n";
    for (const CategoryStat& stat : stats) {
        double pct = (static_cast<double>(stat.count) * 100.0) / static_cast<double>(total);
        std::cout << stat.displayName << " | Count: " << stat.count
                  << " | " << pct << "%\n";
    }
    std::cout << "Total: " << total << " (100.0%)\n";
}

std::size_t HashTable::getCapacity() const { return capacity; }
std::size_t HashTable::getEntryCount() const { return entryCount; }
std::size_t HashTable::getCollisionCount() const { return collisionCount; }