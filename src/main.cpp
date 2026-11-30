#include <iostream>
#include <fstream>
#include <string>    
#include <vector>
#include <facilitieHash.h>
#include <tree.h>
#include <campusGraph.h>
using namespace std;
//g++ -I include src/main.cpp src/campusGraph.cpp src/facilitieHash.cpp -o program
bool sameName(const string& name1, const string& name2) {
    if(name1.size() != name2.size()) {
        return false;
    }
    for(size_t i = 0; i < name1.size(); ++i) {
        if(tolower(name1[i]) != tolower(name2[i])) {
            return false;
        }
    }
    return true;
}
string trim(const string& str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == string::npos){
        return "";
    }
    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}
void loadBuildingName(const string& filename, vector<string>& buildings) {
    ifstream buildingNamesFile(filename);

    int accepted = 0;
    int rejected = 0;
    int line = 0;

    if (!buildingNamesFile) {
        cerr << "Error opening file: " << filename << endl;
        return;
    }
    string buildingName;

    while(getline(buildingNamesFile, buildingName)){
        ++line;
        buildingName = trim(buildingName);

        if (buildingName.empty()) {
            continue;
        }
        if (buildingName[0] == '#') {
            continue;
        }
        bool duplicate = false;
        for(const string& building : buildings){
            if (sameName(building, buildingName)) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) {
            cout << "Warning: Duplicate building name found in file name: " << filename << ", building name: " << buildingName << endl;
            rejected++;
            continue;
        }

        buildings.push_back(buildingName);
        
        accepted++;
    }
  
    buildingNamesFile.close();
    cout << "Building names loaded: " << accepted << " accepted, " << rejected << " rejected." << endl;
}
int findBuilding(const vector<string>& buildings, const string& buildingName) {
    for(int i = 0; i < buildings.size(); i++){
        if (buildings[i] == buildingName) {
            return i;
        }
    }
    return -1;
}
void loadConnections(const string& filename, vector<string>& buildings, vector<vector<int>>& adjacencyList) {
    ifstream connectionsFile(filename);
    int accepted = 0;
    int rejected = 0;
    int line = 0;

    if (!connectionsFile) {
        cerr << "Error opening file: " << filename << endl;
        return;
    }
    string connection;

    while(getline(connectionsFile, connection)){
        ++line;
        connection = trim(connection);

        if (connection.empty()) {
            continue;
        }
        if (connection[0] == '#') {
            continue;
        }
        size_t delimiterPos = connection.find('|');
        if (delimiterPos == string::npos || connection.find('|', delimiterPos + 1) != string::npos) {
            cout << "Warning: Invalid connection format in file name: " << filename << ", line: " << line << endl;
            rejected++;
            continue;
        }

        string fromBuilding = trim(connection.substr(0, delimiterPos));
        string toBuilding = trim(connection.substr(delimiterPos + 1));

        int fromIndex = findBuilding(buildings, fromBuilding);
        int toIndex = findBuilding(buildings, toBuilding);

        if (fromIndex == -1 || toIndex == -1) {
            cout << "Warning: One or both buildings not found for connection in file name: " << filename << ", line: " << line << endl;
            rejected++;
            continue;
        }

        // Check for duplicate connections
        bool duplicateConnection = false;
        for(int neighbor : adjacencyList[fromIndex]) {
            if (neighbor == toIndex) {
                duplicateConnection = true;
                break;
            }
        }
        if (duplicateConnection) {
            cout << "Warning: Duplicate connection found in file name: " << filename << ", line: " << line << endl;
            rejected++;
            continue;
        }

        adjacencyList[fromIndex].push_back(toIndex);
        adjacencyList[toIndex].push_back(fromIndex);
        
        accepted++;
    }
  
    connectionsFile.close();
    cout << "Connections loaded: " << accepted << " accepted, " << rejected << " rejected." << endl;
    
}
void loadFacilities(const string& filename, FacilitiesHash& facilitiesHash, const vector<string>& buildings) {
    ifstream facilityFile(filename);
    int accepted = 0;
    int rejected = 0;
    int line = 0;

    if(!facilityFile.is_open()) {
        cout << "Error: Unable to open facility file: " << filename << endl;
        return;
    }
    string facility;
    while(getline(facilityFile, facility)) {
        line++;
        facility = trim(facility);
        
        if(facility.empty() || facility[0] == '#') {
            continue;
        }
        size_t first = facility.find('|');
        if(first == string::npos) {
            cout << "Warning: Invalid facility format in file name: " << filename << ", line: " << line << endl;
            rejected++;
            continue;
        }
        size_t second = facility.find('|', first + 1);
        if(second == string::npos) {
            cout << "Warning: Invalid facility format in file name: " << filename << ", line: " << line << endl;
            rejected++;
            continue;
        }
        size_t third = facility.find('|', second + 1);
        if(facility.find('|', third + 1) != string::npos) {
            cout << "Too much fields. Input must be in the format: ID|Name|Building|Category" << endl;
            rejected++;
            continue;
        }
        if(third == string::npos) {
            cout << "Warning: Invalid facility format in file name: " << filename << ", line: " << line << endl;
            rejected++;
            continue;
        }
        string facilityID = trim(facility.substr(0, first));
        string facilityName = trim(facility.substr(first + 1, second - first - 1));
        string buildingName = trim(facility.substr(second + 1, third - second - 1));
        string facilityCategory = trim(facility.substr(third + 1));

        if(facilityID.empty() || facilityName.empty() || buildingName.empty() || facilityCategory.empty()) {
            cout << "Warning: Invalid facility entry in file name: " << filename << ", line: " << line << endl;
            rejected++;
            continue;
        }
        for (char& c : facilityID) {
            c = static_cast<char>(toupper(c));
        }
        if(facilityID.length() != 4 || facilityID[0] != 'F' || !isdigit(facilityID[1]) || !isdigit(facilityID[2]) || !isdigit(facilityID[3])) {
            cout << "Warning: Invalid facility ID length in file name: " << filename << ", line: " << line << endl;
            rejected++;
            continue;
        }

        int buildingIndex = findBuilding(buildings, buildingName);
        if(buildingIndex == -1) {
            cout << "Warning: Building not found for facility in file name: " << filename << ", line: " << line << endl;
            rejected++;
            continue;
        }
        /*
        check if the id already exists in the facilities hashtable
        if duplicate facility ID is found, print a warning and reject the entry.
        insert the valid facility into the facilities hashtable
        */
        if(facilitiesHash.search(facilityID) != nullptr) {
            cout << "Warning: Duplicate facility ID in file name: " << filename << ", line: " << line << endl;
            rejected++;
            continue;
        }
        facilitiesHash.insert(facilityID, facilityName, buildingName, facilityCategory);
        accepted++;
    }
    facilityFile.close();
    cout << "Facilities loaded: " << accepted << " accepted, " << rejected << " rejected." << endl;
    facilitiesHash.displayStats();

}
void loadDepartments(const string& filename, DepartmentTree& departmentTree) {
    ifstream departmentFile(filename);
    int accepted = 0;
    int rejected = 0;
    int line = 0;

    if(!departmentFile.is_open()) {
        cout << "Error: Unable to open department file: " << filename << endl;
        return;
    }
    string department;
    while(getline(departmentFile, department)) {
        line++;
        department = trim(department);
        
        if(department.empty() || department[0] == '#') {
            continue;
        }
        size_t position = department.find('|');
        if(position == string::npos || department.find('|', position + 1) != string::npos) {
            cout << "Warning: Invalid department format in file name: " << filename << ", line: " << line << endl;
            rejected++;
            continue;
        }
        string departmentName = trim(department.substr(0, position));
        string parentDepartmentName = trim(department.substr(position + 1));

        if(departmentName.empty()) {
            cout << "Warning: Invalid department entry in file name: " << filename << ", line: " << line << endl;
            rejected++;
            continue;
        }

        string error;
        if(parentDepartmentName.empty() || parentDepartmentName == "None" || parentDepartmentName == "none" || parentDepartmentName == "NONE") {
            if(!departmentTree.addRoot(departmentName, error)) {
                cout << "Error adding root department in file name: " << filename << ", line: " << line << ": " << error << endl;
                rejected++;
                continue;
            }
        } else {
            if(!departmentTree.addChild(departmentName, parentDepartmentName, error)) {
                cout << "Error adding child department in file name: " << filename << ", line: " << line << ": " << error << endl;
                rejected++;
                continue;
            }
        }
        accepted++;
    }
    departmentFile.close();
    cout << "Departments loaded: " << accepted << " accepted, " << rejected << " rejected." << endl;
}


int main(){

    FacilitiesHash facilitiesHash;
    vector<string> buildings;
    vector<vector<int>> adjacencyList; 
    CampusGraph campusGraph;
    DepartmentTree departmentTree;
    
    loadBuildingName("data/BuildingName.txt", buildings);
    adjacencyList.resize(buildings.size());
    loadConnections("data/connections.txt", buildings, adjacencyList);
    loadFacilities("data/Facilities.txt", facilitiesHash, buildings);
    loadDepartments("data/Departments.txt", departmentTree);

    campusGraph.updateGraph(buildings, adjacencyList);
    
    int choice;
    int loopCount = 0;
    //declare variables for user input
    string error;
    string facilityID;
    string facilityName;
    string facilityCategory;
    string departmentName;
    string parentDepartmentName;
    string startingBuilding;
    string destinationBuilding;

    //print campus graph for testing
    
    
    
    while (choice != 18){
        if (loopCount > 100) {
            cout << "Too many invalid inputs. Exiting program." << endl;
            break;
        }
        cout << endl << endl;
        cout << "==== Campus Navigation and Facilities System ====" << endl;
        cout << " 1. Visit all facilities: " << endl;
        cout << " 2. Search Facilities by ID" << endl;
        cout << " 3. Search Facilities by Name" << endl;
        cout << " 4. Search Facilities by Category" << endl;
        cout << " 5. View campus Graph" << endl; // me
        cout << " 6. Display graph counts and degrees" << endl; // me
        cout << " 7. Find reachable buildings" << endl; //me
        cout << " 8. Find shortest path " << endl; // me
        cout << " 9. Add departments" << endl;
        cout << "10. Search departments" << endl;
        cout << "11. Display departments hierarchy" << endl;
        cout << "12. Preorder traversal" << endl;
        cout << "13. Postorder traversal" << endl;
        cout << "14. Level-order traversal" << endl;
        cout << "15. Department Stats" << endl;
        cout << "16. Facility Category Report" << endl;
        cout << "17. Graph connectivity Report" << endl; // me
        cout << "18. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        cout << endl << endl;
        switch(choice) {
            case 1:
                facilitiesHash.displayFacilities();
                break;
            case 2:{
                cout << "Enter the facility ID: ";
                cin >> facilityID;
                facility* result = facilitiesHash.search(facilityID);
                if (result) {
                    cout << "Facility ID: " << result->id << "| Name: " << result->name << "| Building: " << result->buildingName << "| Category: " << result->category << endl;
                } else {
                    cout << "Facility with ID " << facilityID << " not found." << endl;
                }
                break;
            }

            case 3: {
                // Search Facilities by Name - Samuel A
                cout << "Enter the facility name: ";
                cin.ignore(); // Clear the newline character from the input buffer
                getline(cin, facilityName);
                // Implement the search by name functionality here
                facility* result = facilitiesHash.searchByName(facilityName);
                if (result) {
                    cout << "Facility ID: " << result->id << "| Name: " << result->name << "| Building: " << result->buildingName << "| Category: " << result->category << endl;
                } else {
                    cout << "Facility with name " << facilityName << " not found." << endl;
                }
            
                break;
            }

            case 4: {
                // Search Facilities by Category - Samuel A
                cout << "Enter the facility category: ";
                cin.ignore(); // Clear the newline character from the input buffer
                getline(cin, facilityCategory);
                // Implement the search by category functionality here
                bool resultCategory = facilitiesHash.searchByCategory(facilityCategory);
                if (resultCategory) {
                    cout << "Facilities with category " << facilityCategory << " found." << endl;
                } else {
                    cout << "Facility with category " << facilityCategory << " not found." << endl;
                }
            
                break;
            }

            case 5:
                campusGraph.displayGraph(buildings, adjacencyList);
                break;
            case 6:

                campusGraph.graphCountsAndDegrees(buildings, adjacencyList);
                break;
            case 7:
                cout << "Enter the starting building: ";
                cin.ignore(); // Clear the newline character from the input buffer
                getline(cin, startingBuilding);
                trim(startingBuilding);
                campusGraph.bfsSearch(startingBuilding, buildings, adjacencyList);
                
                break;
            case 8:
                cout << "Enter the starting building: ";
                cin.ignore(); // Clear the newline character from the input buffer
                getline(cin, startingBuilding);
                trim(startingBuilding);
                cout << "Enter the destination building: ";
                getline(cin, destinationBuilding);
                trim(destinationBuilding);
                campusGraph.shortestPath(startingBuilding, destinationBuilding, buildings, adjacencyList);
                break;  
            case 9: {
                // Add Departments
                cout << "Enter the department name: ";
                cin.ignore(); // Clear the newline character from the input buffer
                getline(cin, departmentName);
                cout << "Enter the parent department name or 'None' if it's a root department: ";

                getline(cin, parentDepartmentName);

                // if the user enters "None" for the parent department, we will treat it as a root department

                if (parentDepartmentName == "None" || parentDepartmentName == "none" || parentDepartmentName == "NONE") {
                    departmentTree.addRoot(departmentName, error);
                    if (!error.empty()) {
                        cout << "Error adding root department: " << error << endl;
                    } else {
                        cout << "Root department added successfully." << endl;
                    }
                }
                
                //adding a child department to the tree
                else {
                    if (!departmentTree.addChild(departmentName, parentDepartmentName, error)) {
                        cout << "Error adding department: " << error << endl;
                    } else {
                        cout << "Department added successfully." << endl;
                    }
                }
                
            
                break;
            }

            case 10:{
                // Search Departments  
                cin.ignore(); // Clear the newline character from the input buffer
                cout << "Enter the department name to search: ";
                getline(cin, departmentName);
                // Implement the search department functionality here
                DepartmentNode* departmentResult = departmentTree.find(departmentName);
                if (departmentResult) {
                    cout << "Department found: " << departmentResult->name << endl;
                    cout << "Parent: " << (departmentResult->parent ? departmentResult->parent->name : "None") << endl;
                    cout << "Direct children: " << departmentResult->children.size() << endl;
                    cout << "Depth: " << departmentResult->depth << endl;
                } else {
                    cout << "Department with name \"" << departmentName << "\" not found." << endl;
                }
                break;
            }

            case 11:
                // Display Departments Hierarchy
                departmentTree.displayHierarchy();
                break;
            case 12:
                // Preorder Traversal 
                departmentTree.displayPreorder();
                break;
            case 13:
                // Postorder Traversal 
                departmentTree.displayPostorder();
                break;
            case 14:
                // Level-order Traversal
                departmentTree.displayLevelOrder();
                break;
            case 15:
                // Department Stats
                departmentTree.displayStatistics();
                break;
            case 16:
                // Facility Category Report 
                facilitiesHash.facilityCategoryReport();
                break;
            case 17:
                campusGraph.connectivityReport(buildings, adjacencyList);
                break;
            case 18:    
            cout << "Thank you for using the Campus Navigation and Facilities System." << endl;
                
                break;

            default:
                cout << "Invalid choice. Please try again." << endl;
                cin.clear(); // Clear the error state of cin
                cin.ignore();
                loopCount++; // Increment loop count for invalid input
                break;
        }
    }
    return 0;
}
