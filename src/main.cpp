#include <iostream>
#include <fstream>
#include <string>    
#include <vector>
#include <facilitieHash.h>
#include <campusGraph.h>
#include <tree.h>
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
void loadConnections(const string& filename, vector<string>& buildings, vector<vector<int>>& adjacencyList){
    ifstream connectionFile(filename);
    int accepted = 0;
    int rejected = 0;
    int line = 0;

    if (!connectionFile) {
        cerr << "Error opening file: " << filename << endl;
        return;
    }
    string connection;
    while(getline(connectionFile, connection)) {
        line++;
        connection = trim(connection);
        if (connection.empty() || connection[0] == '#') {
            continue;
        }
        size_t position = connection.find('|');
        if(position == string::npos || connection.find('|', position + 1) != string::npos) {
            cout << "Warning: Invalid connection format in file name: " << filename << ", line: " << line << endl;
            rejected++;
            continue;
        }
        string buildingA = trim(connection.substr(0, position));
        string buildingB = trim(connection.substr(position + 1));

        if (buildingA.empty() || buildingB.empty()) {
            cout << "Warning: Invalid connection format in file name: " << filename << ", line: " << line << endl;
            rejected++;
            continue;
        }

        int indexA = findBuilding(buildings, buildingA);
        int indexB = findBuilding(buildings, buildingB);
        
        if (indexA == -1 || indexB == -1) {
            cout << "Warning: Building not found in file name: " << filename << ", line: " << line << endl;
            rejected++;
            continue;
        }

        if (indexA == indexB) {
            cout << "Warning: Connection between the same building in file name: " << filename << ", line: " << line << endl;
            rejected++;
            continue;
        }
        bool duplicate = false;
        for(int neighbor : adjacencyList[indexA]) {
            if (neighbor == indexB) {
                duplicate = true;
                break;
            }
        }

        if (duplicate) {
            cout << "Warning: Duplicate connection found in file name: " << filename << ", line: " << line << endl;
            rejected++;
            continue;
        }

        adjacencyList[indexA].push_back(indexB);
        adjacencyList[indexB].push_back(indexA);
        accepted++;
    
    
    }
    connectionFile.close();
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
void loadDepartments(const string& filename, DepartmentTree& tree) {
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
        
        size_t pos = department.find('|');
        if(pos == string::npos || department.find('|', pos + 1) != string::npos) {
            cout << "Warning: Invalid department format in file name: " << filename << ", line: " << line << endl;
            rejected++;
            continue;
        }

        string departmentName = trim(department.substr(0, pos));
        string parentName = trim(department.substr(pos + 1));

        if(departmentName.empty() || parentName.empty()) {
            cout << "Warning: Invalid department entry in file name: " << filename << ", line: " << line << endl;
            rejected++;
            continue;
        }

        string error;
        bool ok;

        if (tree.isEmpty()) {
            // root must have NONE as parent otherwise the tree doesn't work
            if (!sameName(parentName, "NONE")) {
                cout << "Warning: " << filename << ", line " << line
                     << ": first department must have parent NONE (found \""
                     << parentName << "\")" << endl;
                rejected++;
                continue;
            }
            ok = tree.addRoot(departmentName, error);
        }
        else {
            // we don't accept repeating names        
            ok = tree.addChild(departmentName, parentName, error);
        }

        if (!ok) {
            cout << "Warning: " << filename << ", line " << line << ": " << error << endl;
            rejected++;
            continue;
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
    DepartmentTree tree;
    loadBuildingName("data/BuildingName.txt", buildings);
    adjacencyList.resize(buildings.size());
    loadConnections("data/connections.txt", buildings, adjacencyList);
    loadFacilities("data/Facilities.txt", facilitiesHash, buildings);
    loadDepartments("data/departments.txt", tree);

    CampusGraph campusGraph;
    int choice;
    string facilityID;
    string startingBuilding;
    while (choice != 10){
        cout << "==== Campus Navigation and Facilities System ====" << endl;
        cout << "1. Visit all facilities: " << endl;
        cout << "2. Search Facilities by ID" << endl;
        cout << "3. Search Facilities by Name" << endl;
        cout << "4. Search Facilities by Category" << endl;
        cout << "5. View campus Graph" << endl; // me
        cout << "6. Display graph counts and degrees" << endl; // me
        cout << "7. Find reachable buildings" << endl; //me
        cout << "8. Find shortest path " << endl; // me
        cout << "9. Add departments" << endl;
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
        cin.ignore(10000, '\n');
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
            case 3: 
                // Search Facilities by Name
                break;
            case 4:
                // Search Facilities by Category
                break;
            case 5:
                campusGraph.displayGraph(buildings, adjacencyList);
                break;
            case 6:
                campusGraph.graphCountsAndDegrees(buildings, adjacencyList);
                break;
            case 7:
                cout << "Enter the starting building: ";
                cin >> startingBuilding;
                campusGraph.bfsSearch(startingBuilding, buildings, adjacencyList);
                break;
            case 8:
                campusGraph.shortestPath(startingBuilding, startingBuilding);
                break;  
            case 9:{
                // Add Departments
                string name, parent, err;
                cout << "Department name: "; getline(cin, name);
                if (trim(name).empty()) { 
                    cout << "Error: name cannot be blank." << endl; 
                    break; 
               }   
               bool ok;
               if (tree.isEmpty()) {
                   ok = tree.addRoot(name, err);   //We need to have a parent name
               }
               else {
               cout << "Parent name: "; 
               getline(cin, parent);
               if (trim(parent).empty()) { 
                   cout << "Error: name cannot be blank." << endl; 
                   break; 
               }
               ok = tree.addChild(name, parent, err);     
               }
               cout << (ok ? "Department added." : "Error: " + err) << endl;
               break;
        }
            case 10:{
                // Search Departments
                string n; 
                cout << "Department name: "; 
                getline(cin, n);
                if (trim(n).empty()){ 
                     cout << "Error: name cannot be blank." << endl;
                }
                else {
                    tree.displaySearch(n);
                }
                break; 
            }
            case 11:
                // Display Departments Hierarchy
                tree.displayHierarchy();
                break;
            case 12:
                // Preorder Traversal
                tree.displayPreorder();
                break;
            case 13:
                // Postorder Traversal
                tree.displayPostorder();
                break;
            case 14:
                // Level-order Traversal
                tree.displayLevelOrder();
                break;
            case 15:
                // Department Stats
                tree.displayStatistics();
                break;  
            case 16:
                // Facility Category Report
                
                break;
            case 17:
                campusGraph.connectivityReport(buildings, adjacencyList);
                break;
            case 18:    
            cout << "Thank you for using the Campus Navigation and Facilities System." << endl;
            default:
                cout << "Invalid choice. Please try again." << endl;
                break;
        }
    }
    return 0;
}
