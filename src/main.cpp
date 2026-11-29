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
#include <sstream>
#include <string>
#include <vector>

std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (std::string::npos == first) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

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

// Member A: Load Facilities (will be updated with Member A's final branch)
void loadFacilities(const std::string& directory, HashTable& hashTable) {
    std::string filepath = directory + "/facilities.txt";
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open " << filepath << "\n";
        return;
    }

    std::string line;
    int lineNumber = 0;
    int accepted = 0;
    int rejected = 0;

    while (std::getline(file, line)) {
        lineNumber++;
        std::string trimmedLine = trim(line);

        if (trimmedLine.empty() || trimmedLine[0] == '#') continue;

        std::vector<std::string> fields = split(line, '|');

        if (fields.size() != 4) {
            std::cout << "Warning: facilities.txt line " << lineNumber
                      << " rejected (invalid field count).\n";
            rejected++;
            continue;
        }

        std::string id = fields[0];
        std::string name = fields[1];
        std::string building = fields[2];
        std::string category = fields[3];

        if (id.empty() || name.empty() || building.empty() || category.empty()) {
            std::cout << "Warning: facilities.txt line " << lineNumber
                      << " rejected (empty field).\n";
            rejected++;
            continue;
        }

        std::string upperId = HashTable::toUppercase(id);
        if (upperId.length() != 4 || upperId[0] != 'F' ||
            !isdigit(upperId[1]) || !isdigit(upperId[2]) || !isdigit(upperId[3])) {
            std::cout << "Warning: facilities.txt line " << lineNumber
                      << " rejected (invalid ID format).\n";
            rejected++;
            continue;
        }

        Facility f(id, name, building, category);

        if (hashTable.insert(f)) {
            accepted++;
        } else {
            std::cout << "Warning: facilities.txt line " << lineNumber
                      << " rejected (duplicate ID).\n";
            rejected++;
        }
    }

    std::cout << "facilities.txt: " << accepted << " accepted, "
              << rejected << " rejected ";
    std::cout << "(hash capacity " << hashTable.getCapacity()
              << ", entries " << hashTable.getEntries()
              << ", collisions " << hashTable.getCollisions() << ")\n";
}

// Member C: Load Departments (with M1 fixes: root NONE enforcement & exact rejection reasons)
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
                      << " rejected (invalid field count; expected 2).\n";
            rejected++;
            continue;
        }

        std::string reason;
        if (tree.addDepartment(fields[0], fields[1], reason)) {
            accepted++;
        } else {
            std::cout << "Warning: departments.txt line " << lineNumber
                      << " rejected (" << reason << ").\n";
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

    HashTable facilityTable(50);
    CampusGraph campusGraph;
    DepartmentTree departmentTree;

    loadBuildings(dataDir, campusGraph);
    loadConnections(dataDir, campusGraph);
    loadFacilities(dataDir, facilityTable);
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
            facilityTable.displayAllInOrder();
        } else if (choice == 2) {
            std::string searchId;
            std::cout << "Enter Facility ID: ";
            if (!std::getline(std::cin, searchId)) break;

            std::string upperSearchId = HashTable::toUppercase(trim(searchId));

            if (upperSearchId.length() != 4 || upperSearchId[0] != 'F' ||
                !isdigit(upperSearchId[1]) || !isdigit(upperSearchId[2]) ||
                !isdigit(upperSearchId[3])) {
                std::cout << "Invalid format: an ID is F followed by "
                             "exactly three digits.\n";
                continue;
            }

            Facility found("", "", "", "");
            if (facilityTable.searchById(upperSearchId, found)) {
                std::cout << "Found: ";
                found.display();
            } else {
                std::cout << "Not found: " << upperSearchId << "\n";
            }
        } else if (choice == 3) {
            // TODO (Member A - Samyog): Wire up facilityTable.searchByName(name)
            std::cout << "Search facility by name (Option 3) will be integrated by Member A.\n";
        } else if (choice == 4) {
            // TODO (Member A - Samyog): Wire up facilityTable.searchByCategory(category)
            std::cout << "Search facility by category (Option 4) will be integrated by Member A.\n";
        } else if (choice == 5) {
            campusGraph.displayGraph();
        } else if (choice == 6) {
            campusGraph.displayCountsAndDegrees();
        } else if (choice == 7) {
            std::string startBuilding;
            std::cout << "Enter start building: ";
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

                std::string reason;
                if (departmentTree.addDepartment(rootName, "NONE", reason)) {
                    std::cout << "Root department added successfully.\n";
                } else {
                    std::cout << "Error: " << reason << ".\n";
                }
            } else {
                std::cout << "Enter new department name: ";
                std::string name;
                if (!std::getline(std::cin, name)) break;

                if (trim(name).empty()) {
                    std::cout << "Error: Name cannot be blank.\n";
                    continue;
                }

                std::cout << "Enter existing parent department name: ";
                std::string parent;
                if (!std::getline(std::cin, parent)) break;

                std::string reason;
                if (departmentTree.addDepartment(name, parent, reason)) {
                    std::cout << "Department added successfully.\n";
                } else {
                    std::cout << "Error: " << reason << ".\n";
                }
            }
        } else if (choice == 10) {
            // Member C (M1): Search department
            std::string searchName;
            std::cout << "Enter department name to search: ";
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
            // Member C (Final): Postorder traversal
            departmentTree.displayPostorder();
        } else if (choice == 14) {
            // Member C (Final): Level-order traversal
            departmentTree.displayLevelOrder();
        } else if (choice == 15) {
            // Member C (Final): Department statistics
            departmentTree.displayStatistics();
        } else if (choice == 16) {
            // TODO (Member A - Samyog): Wire up facilityTable.displayCategoryReport()
            std::cout << "Facility category report (Option 16) will be integrated by Member A.\n";
        } else if (choice == 17) {
            // TODO (Member B - Sid): Wire up campusGraph.displayConnectivityReport()
            std::cout << "Graph connectivity report (Option 17) will be integrated by Member B.\n";
        }
    }

    return 0;
}