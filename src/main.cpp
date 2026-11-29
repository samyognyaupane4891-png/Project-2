// File: main.cpp
// Purpose: Coordinates file loading, validation warnings, load summaries, and the Final interactive menu.
// Author: Samyog Nyaupane, Siddhanta Tripathi, Aayush Shrestha

#include "DepartmentTree.h"
#include "Facility.h"
#include "HashTable.h"
#include "CampusGraph.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

// Trims leading and trailing spaces, tabs, carriage returns (\r), and newlines.
std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (std::string::npos == first) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

// Converts ASCII letters to uppercase.
std::string toUpper(const std::string& str) {
    std::string out = str;
    for (char& ch : out) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return out;
}

// Splits a line by delimiter while preserving trailing empty fields and trimming each field.
std::vector<std::string> split(const std::string& line, char delimiter) {
    std::vector<std::string> tokens;
    size_t start = 0;
    while (true) {
        size_t pos = line.find(delimiter, start);
        if (pos == std::string::npos) {
            tokens.push_back(trim(line.substr(start)));
            break;
        }
        tokens.push_back(trim(line.substr(start, pos - start)));
        start = pos + 1;
    }
    return tokens;
}

// Validates an already-uppercase facility ID: 'F' followed by exactly 3 digits.
bool isValidFacilityId(const std::string& upperId) {
    if (upperId.length() != 4 || upperId[0] != 'F') return false;
    for (size_t i = 1; i < 4; ++i) {
        if (!std::isdigit(static_cast<unsigned char>(upperId[i]))) return false;
    }
    return true;
}

// Safely parses a menu choice line (rejects blanks, letters, and numbers outside 0-17).
bool parseMenuChoice(const std::string& line, int& choice) {
    std::string cleaned = trim(line);
    if (cleaned.empty()) return false;
    for (char ch : cleaned) {
        if (!std::isdigit(static_cast<unsigned char>(ch))) return false;
    }
    try {
        int val = std::stoi(cleaned);
        if (val < 0 || val > 17) return false;
        choice = val;
        return true;
    } catch (...) {
        return false;
    }
}

// Member B: Load Buildings
void loadBuildings(const std::string& directory, CampusGraph& graph) {
    std::string filepath = directory + "/buildings.txt";
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open " << filepath << "\n";
        std::cout << "buildings.txt: 0 accepted, 0 rejected\n";
        return;
    }

    std::string line;
    int lineNumber = 0, accepted = 0, rejected = 0;
    while (std::getline(file, line)) {
        lineNumber++;
        std::string trimmedLine = trim(line);
        if (trimmedLine.empty() || trimmedLine[0] == '#') continue;

        if (graph.addBuilding(trimmedLine)) {
            accepted++;
        } else {
            std::cout << "Warning: buildings.txt line " << lineNumber
                      << " rejected (duplicate name).\n";
            rejected++;
        }
    }
    std::cout << "buildings.txt: " << accepted << " accepted, "
              << rejected << " rejected\n";
}

// Member B: Load Connections
void loadConnections(const std::string& directory, CampusGraph& graph) {
    std::string filepath = directory + "/connections.txt";
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open " << filepath << "\n";
        std::cout << "connections.txt: 0 accepted, 0 rejected\n";
        return;
    }

    std::string line;
    int lineNumber = 0, accepted = 0, rejected = 0;
    while (std::getline(file, line)) {
        lineNumber++;
        std::string trimmedLine = trim(line);
        if (trimmedLine.empty() || trimmedLine[0] == '#') continue;

        std::vector<std::string> fields = split(line, '|');
        if (fields.size() != 2) {
            std::cout << "Warning: connections.txt line " << lineNumber
                      << " rejected (invalid format).\n";
            rejected++;
            continue;
        }

        if (fields[0].empty() || fields[1].empty()) {
            std::cout << "Warning: connections.txt line " << lineNumber
                      << " rejected (empty field).\n";
            rejected++;
            continue;
        }

        if (!graph.hasBuilding(fields[0]) || !graph.hasBuilding(fields[1])) {
            std::cout << "Warning: connections.txt line " << lineNumber
                      << " rejected (unknown building).\n";
            rejected++;
            continue;
        }

        if (graph.addConnection(fields[0], fields[1])) {
            accepted++;
        } else {
            std::cout << "Warning: connections.txt line " << lineNumber
                      << " rejected (duplicate or self-connection).\n";
            rejected++;
        }
    }
    std::cout << "connections.txt: " << accepted << " accepted, "
              << rejected << " rejected\n";
}

// Member A: Load Facilities (with M1 fixes: uppercase ID, building validation, canonical building name)
void loadFacilities(const std::string& directory, const CampusGraph& graph, HashTable& hashTable) {
    std::string filepath = directory + "/facilities.txt";
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open " << filepath << "\n";
        std::cout << "facilities.txt: 0 accepted, 0 rejected "
                  << "(hash capacity " << hashTable.getCapacity()
                  << ", entries " << hashTable.getEntryCount()
                  << ", collisions " << hashTable.getCollisionCount() << ")\n";
        return;
    }

    std::string line;
    int lineNumber = 0;
    int accepted = 0;
    int rejected = 0;

    while (std::getline(file, line)) {
        lineNumber++;
        std::string trimmedLine = trim(line);

        // Skip empty lines and comment lines
        if (trimmedLine.empty() || trimmedLine[0] == '#') continue;

        std::vector<std::string> fields = split(line, '|');

        // 1. Validate field count
        if (fields.size() != 4) {
            std::cout << "Warning: facilities.txt line " << lineNumber
                      << " rejected (invalid field count).\n";
            rejected++;
            continue;
        }

        std::string rawId = fields[0];
        std::string name = fields[1];
        std::string rawBuilding = fields[2];
        std::string category = fields[3];

        // 2. Validate empty fields
        if (rawId.empty() || name.empty() || rawBuilding.empty() || category.empty()) {
            std::cout << "Warning: facilities.txt line " << lineNumber
                      << " rejected (empty field).\n";
            rejected++;
            continue;
        }

        // 3. Normalize ID to uppercase before validation, hashing, and storage
        std::string upperId = toUpper(rawId);
        if (!isValidFacilityId(upperId)) {
            std::cout << "Warning: facilities.txt line " << lineNumber
                      << " rejected (invalid ID format '" << rawId << "').\n";
            rejected++;
            continue;
        }

        // 4. Validate building against buildings.txt and store its canonical spelling
        std::string canonicalBuilding = graph.getCanonicalName(rawBuilding);
        if (canonicalBuilding.empty()) {
            std::cout << "Warning: facilities.txt line " << lineNumber
                      << " rejected (unknown building '" << rawBuilding << "').\n";
            rejected++;
            continue;
        }

        // 5. Insert into custom hash table (rejects duplicate IDs case-insensitively)
        Facility f(upperId, name, canonicalBuilding, category);
        if (hashTable.insert(f)) {
            accepted++;
        } else {
            std::cout << "Warning: facilities.txt line " << lineNumber
                      << " rejected (duplicate ID '" << upperId << "').\n";
            rejected++;
        }
    }

    // LOAD-4 & HASH-7: Facilities Load Summary
    std::cout << "facilities.txt: " << accepted << " accepted, "
              << rejected << " rejected "
              << "(hash capacity " << hashTable.getCapacity()
              << ", entries " << hashTable.getEntryCount()
              << ", collisions " << hashTable.getCollisionCount() << ")\n";
}

// Member C: Load Departments
void loadDepartments(const std::string& directory, DepartmentTree& tree) {
    std::string filepath = directory + "/departments.txt";
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open " << filepath << "\n";
        std::cout << "departments.txt: 0 accepted, 0 rejected\n";
        return;
    }

    std::string line;
    int lineNumber = 0, accepted = 0, rejected = 0;
    while (std::getline(file, line)) {
        lineNumber++;
        std::string trimmedLine = trim(line);
        if (trimmedLine.empty() || trimmedLine[0] == '#') continue;

        std::vector<std::string> fields = split(line, '|');
        if (fields.size() != 2) {
            std::cout << "Warning: departments.txt line " << lineNumber
                      << " rejected (invalid format).\n";
            rejected++;
            continue;
        }

        std::string name = fields[0];
        std::string parentName = fields[1];

        if (name.empty() || parentName.empty()) {
            std::cout << "Warning: departments.txt line " << lineNumber
                      << " rejected (empty field).\n";
            rejected++;
            continue;
        }

        if (tree.addDepartment(name, parentName)) {
            accepted++;
        } else {
            std::cout << "Warning: departments.txt line " << lineNumber
                      << " rejected (duplicate name or unknown parent).\n";
            rejected++;
        }
    }
    std::cout << "departments.txt: " << accepted << " accepted, "
              << rejected << " rejected\n";
}

int main(int argc, char* argv[]) {
    std::string dataDir = "data";
    if (argc > 1) {
        dataDir = argv[1];
    }

    CampusGraph campusGraph;
    HashTable facilityTable(50);
    DepartmentTree departmentTree;

    // Load all four files in the required order (LOAD-1)
    loadBuildings(dataDir, campusGraph);
    loadConnections(dataDir, campusGraph);
    loadFacilities(dataDir, campusGraph, facilityTable);
    loadDepartments(dataDir, departmentTree);

    std::string inputLine;
    while (true) {
        std::cout << "\n--- Smart Campus Navigation Menu ---\n";
        std::cout << "1. View all facilities\n";
        std::cout << "2. Search facility by ID\n";
        std::cout << "3. Search facility by name\n";
        std::cout << "4. Search facility by category\n";
        std::cout << "5. View campus graph\n";
        std::cout << "6. Display graph counts and degrees\n";
        std::cout << "7. Find reachable buildings (BFS)\n";
        std::cout << "8. Find shortest path (BFS)\n";
        std::cout << "9. Add department\n";
        std::cout << "10. Search department\n";
        std::cout << "11. Display department hierarchy\n";
        std::cout << "12. Preorder traversal\n";
        std::cout << "13. Postorder traversal\n";
        std::cout << "14. Level-order traversal\n";
        std::cout << "15. Department statistics\n";
        std::cout << "16. Facility category report\n";
        std::cout << "17. Graph connectivity report\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter choice: ";

        if (!std::getline(std::cin, inputLine)) {
            break;
        }

        int choice = -1;
        if (!parseMenuChoice(inputLine, choice)) {
            std::cout << "Invalid input. Please enter a number between 0 and 17.\n";
            continue;
        }

        if (choice == 0) {
            std::cout << "Exiting...\n";
            break;
        }

        if (choice == 1) {
            // Member A (M1): View all facilities
            facilityTable.displayAll();
        } else if (choice == 2) {
            // Member A (M1): Search facility by ID
            std::cout << "Enter Facility ID: ";
            std::string searchId;
            if (!std::getline(std::cin, searchId)) break;

            std::string upperSearchId = toUpper(trim(searchId));
            if (upperSearchId.empty()) {
                std::cout << "Error: Facility ID cannot be blank.\n";
            } else if (!isValidFacilityId(upperSearchId)) {
                std::cout << "Invalid format: an ID is F followed by exactly three digits.\n";
            } else {
                const Facility* found = facilityTable.findById(upperSearchId);
                if (found != nullptr) {
                    std::cout << "Found: ";
                    found->display();
                } else {
                    std::cout << "Not found: no facility with ID " << upperSearchId << "\n";
                }
            }
        } else if (choice == 3) {
            // Member A (Final): Search facility by name
            std::cout << "Enter facility name: ";
            std::string name;
            if (!std::getline(std::cin, name)) break;
            facilityTable.searchByName(name);
        } else if (choice == 4) {
            // Member A (Final): Search facility by category
            std::cout << "Enter facility category: ";
            std::string category;
            if (!std::getline(std::cin, category)) break;
            facilityTable.searchByCategory(category);
        } else if (choice == 5) {
            // Member B (M1): View campus graph
            campusGraph.displayGraph();
        } else if (choice == 6) {
            // Member B (M1): Display graph counts and degrees
            campusGraph.displayCountsAndDegrees();
        } else if (choice == 7) {
            // Member B (M1): Find reachable buildings (BFS)
            std::cout << "Enter start building: ";
            std::string startBuilding;
            if (!std::getline(std::cin, startBuilding)) break;
            startBuilding = trim(startBuilding);

            if (startBuilding.empty()) {
                std::cout << "Error: Building name cannot be blank.\n";
            } else {
                campusGraph.bfsReachability(startBuilding);
            }
        } else if (choice == 8) {
            // TODO (Member B - Sid): Wire up campusGraph.shortestPath(start, dest)
            std::cout << "Shortest path (Option 8) will be integrated by Member B.\n";
        } else if (choice == 9) {
            // Member C (M1): Add department
            if (departmentTree.isEmpty()) {
                std::cout << "Tree is empty. Enter root department name: ";
                std::string rootName;
                if (!std::getline(std::cin, rootName)) break;
                rootName = trim(rootName);

                if (rootName.empty()) {
                    std::cout << "Error: Name cannot be blank.\n";
                } else if (departmentTree.addDepartment(rootName, "NONE")) {
                    std::cout << "Root department added successfully.\n";
                }
            } else {
                std::cout << "Enter new department name: ";
                std::string name;
                if (!std::getline(std::cin, name)) break;

                std::cout << "Enter existing parent department name: ";
                std::string parent;
                if (!std::getline(std::cin, parent)) break;

                name = trim(name);
                parent = trim(parent);

                if (name.empty() || parent.empty()) {
                    std::cout << "Error: Name and parent cannot be blank.\n";
                } else if (departmentTree.addDepartment(name, parent)) {
                    std::cout << "Department added successfully.\n";
                } else {
                    std::cout << "Error: Duplicate department name or unknown parent.\n";
                }
            }
        } else if (choice == 10) {
            // Member C (M1): Search department
            std::cout << "Enter department name to search: ";
            std::string searchName;
            if (!std::getline(std::cin, searchName)) break;
            searchName = trim(searchName);

            if (searchName.empty()) {
                std::cout << "Error: Name cannot be blank.\n";
            } else if (!departmentTree.searchDepartment(searchName)) {
                std::cout << "Department not found.\n";
            }
        } else if (choice == 11) {
            // Member C (M1): Display department hierarchy
            departmentTree.displayHierarchy();
        } else if (choice == 12) {
            // Member C (M1): Preorder traversal
            departmentTree.displayPreorder();
        } else if (choice == 13) {
            // TODO (Member C - Aayush): Wire up departmentTree.displayPostorder()
            std::cout << "Postorder traversal (Option 13) will be integrated by Member C.\n";
        } else if (choice == 14) {
            // TODO (Member C - Aayush): Wire up departmentTree.displayLevelOrder()
            std::cout << "Level-order traversal (Option 14) will be integrated by Member C.\n";
        } else if (choice == 15) {
            // TODO (Member C - Aayush): Wire up departmentTree.displayStatistics()
            std::cout << "Department statistics (Option 15) will be integrated by Member C.\n";
        } else if (choice == 16) {
            // Member A (Final): Facility category report
            facilityTable.displayCategoryReport();
        } else if (choice == 17) {
            // TODO (Member B - Sid): Wire up campusGraph.displayConnectivityReport()
            std::cout << "Graph connectivity report (Option 17) will be integrated by Member B.\n";
        }
    }

    return 0;
}