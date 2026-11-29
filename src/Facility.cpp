// File: Facility.cpp
// Purpose: Implements Facility methods with automatic uppercase ID normalization.
// Author: Samyog Nyaupane (Member A)

#include "Facility.h"
#include <cctype>
#include <iostream>

namespace {
    std::string trimField(const std::string& s) {
        const std::string ws = " \t\r\n";
        std::size_t start = s.find_first_not_of(ws);
        if (start == std::string::npos) return "";
        std::size_t end = s.find_last_not_of(ws);
        return s.substr(start, end - start + 1);
    }

    std::string toUpperField(const std::string& s) {
        std::string out = s;
        for (char& ch : out) {
            ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        }
        return out;
    }
} // namespace

Facility::Facility(const std::string& id,
                   const std::string& name,
                   const std::string& building,
                   const std::string& category)
    : id(toUpperField(trimField(id))),
      name(trimField(name)),
      building(trimField(building)),
      category(trimField(category)) {}

const std::string& Facility::getId() const { return id; }
const std::string& Facility::getName() const { return name; }
const std::string& Facility::getBuilding() const { return building; }
const std::string& Facility::getCategory() const { return category; }

void Facility::display() const {
    std::cout << id << " | " << name << " | " << building << " | " << category << "\n";
}