SMART CAMPUS NAVIGATION SYSTEM (Final Submission)

Course: CSCE 2110 Data Structures and Algorithms (Project 2)
Language: C++17
Team:

    Samyog Nyaupane (Member A: Facility and HashTable)

    Siddhanta Tripathi (Member B: CampusGraph)

    Aayush Shrestha (Member C: DepartmentTree)

    Project Overview
    The Smart Campus Navigation System is a C++17 console application built using
    custom data structures without relying on STL associative containers
    (std::map, std::unordered_map, std::set). It loads campus buildings, walkway
    connections, facilities, and department hierarchies from text files, validates
    every record, and provides an interactive menu (Options 0 to 17) for searching,
    traversal, shortest path navigation, and summary reporting.

    Project Files
    Root directory: CMakeLists.txt, README.txt, design_document.txt, CONTRIBUTIONS.txt,
     test_results.txt
    Data directory (data/): buildings.txt, connections.txt, facilities.txt,
    departments.txt
    Test data directory (testdata/): Additional edge case and invalid input test files
    Include directory (include/): Facility.h, HashTable.h, CampusGraph.h,
    DepartmentTree.h
    Source directory (src/): main.cpp, Facility.cpp, HashTable.cpp, CampusGraph.cpp,
    DepartmentTree.cpp

    Build and Run Instructions (Linux / UNT CELL Server)
    Compile with C++17 and strict warnings:
    g++ -std=c++17 -Wall -Wextra src/*.cpp -I include -o campus

Run with default data directory (data/):
./campus

Run with a custom data directory (such as testdata/):
./campus testdata

Run memory leak verification with Valgrind:
valgrind --leak-check=full ./campus

Optional build with CMake or CLion:
cmake -B build && cmake --build build

    Input File Formats
    Blank lines and comment lines starting with # are ignored in all data files.
    Outer whitespace is trimmed from all fields.

    buildings.txt
    Format: BuildingName
    Rules: Exactly 1 field with no pipe delimiter, non-empty,
    case-insensitive duplicate names are rejected.

    connections.txt
    Format: BuildingA|BuildingB
    Rules: Exactly 2 fields, both buildings must exist in buildings.txt,
    self-connections and duplicate undirected edges are rejected.

    facilities.txt
    Format: FacilityID|FacilityName|BuildingName|Category
    Rules: Exactly 4 non-empty fields, FacilityID must match F followed by three
    digits (normalized to uppercase), BuildingName must exist in buildings.txt
    (stored using its canonical spelling), duplicate IDs are rejected.

    departments.txt
    Format: DepartmentName|ParentName
    Rules: Exactly 2 non-empty fields, first accepted record must use NONE as
    ParentName, only one root is allowed, parent must already exist, case-insensitive
    duplicate department names are rejected.

    Interactive Menu Options

    View all facilities (Member A, M1)

    Search facility by ID (Member A, M1)

    Search facility by name (Member A, Final)

    Search facility by category (Member A, Final)

    View campus graph (Member B, M1)

    Display graph counts and degrees (Member B, M1)

    Find reachable buildings using BFS (Member B, M1)

    Find shortest path using BFS (Member B, Final)

    Add department (Member C, M1)

    Search department (Member C, M1)

    Display department hierarchy (Member C, M1)

    Preorder traversal (Member C, M1)

    Postorder traversal (Member C, Final)

    Level-order traversal (Member C, Final)

    Department statistics (Member C, Final)

    Facility category report (Member A, Final)

    Graph connectivity report (Member B, Final)

    Exit