// File: Facility.h
// Purpose: Defines the Facility class storing uppercase ID, name, canonical building, and category.
// Author: Samyog Nyaupane (Member A)

#ifndef FACILITY_H
#define FACILITY_H

#include <string>

class Facility {
private:
    std::string id;
    std::string name;
    std::string building;
    std::string category;

public:
    // Constructs a Facility and normalizes the ID to uppercase.
    Facility(const std::string& id,
             const std::string& name,
             const std::string& building,
             const std::string& category);

    // Returns the normalized uppercase facility ID.
    const std::string& getId() const;

    // Returns the facility name.
    const std::string& getName() const;

    // Returns the canonical building name (matching buildings.txt).
    const std::string& getBuilding() const;

    // Returns the facility category.
    const std::string& getCategory() const;

    // Displays the facility record on a single line.
    void display() const;
};

#endif // FACILITY_H