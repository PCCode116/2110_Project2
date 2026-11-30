#include "facilitieHash.h"
#include <iostream>
#include <string>
#include <map>
using namespace std;

FacilitiesHash::FacilitiesHash() {
    tableSize = INITIAL_TABLE_SIZE;
    table = new facility*[tableSize];
    for (int i = 0; i < tableSize; i++) {
        table[i] = nullptr;
    }
    emptySlots = 0;
    collisionCount = 0;
}

FacilitiesHash::~FacilitiesHash() {
    for (int i = 0; i < tableSize; i++) {
        facility* current = table[i];
        while (current != nullptr) {
            facility* next = current->next;
            delete current;
            current = next;
        }
    }
    delete[] table;
}
int FacilitiesHash :: hashFunction(const string& id) const{
    int hash = 0;
    for (int i = 0; i < id.length(); i++) {
        hash += static_cast<int>(id[i]);
    }
    return hash % tableSize;
}
void FacilitiesHash::insert(const string& id, const string& name, const string& buildingName, const string& category){
    string lowID = id;
    for (char& c : lowID) {
        c = static_cast<char>(toupper(c));
    }

    if (search(lowID) != nullptr) {
        cout << "Warning: Facility with ID " << lowID << " already exists." << endl;
        return;
    }

    int index = hashFunction(lowID);
    if(table[index] != nullptr) {
        collisionCount++;
    }

    facility* newNode = new facility(lowID, name, buildingName, category);
    newNode->next = table[index];
    table[index] = newNode;
    emptySlots++;
}

facility* FacilitiesHash::search(const string& id) const{
    string lowID = id;
    for (char& c : lowID) {
        c = static_cast<char>(toupper(c));
    }
    int index = hashFunction(lowID);
    facility* current = table[index];

    while (current != nullptr) {
        if (current->id == lowID) {
            return current;
        }
        current = current->next;
    }
    return nullptr;

}

facility* FacilitiesHash::searchByName(const string& name) const {
    for (int i = 0; i < tableSize; i++) {
        facility* current = table[i];
        while (current != nullptr) {
            if (current->name == name) {
                return current;
            }
            current = current->next;
        }
    }
    return nullptr;
}

bool FacilitiesHash::searchByCategory(const string& category) const {
    //search through the hash table for all facilitys with the given category
    bool found = false;
    for (int i = 0; i < tableSize; i++) {
        facility* current = table[i];
        while (current != nullptr) {
            if (current->category == category) {
                cout << "Facility ID: " << current->id << "| Name: " << current->name << "| Building: " << current->buildingName << "| Category: " << current->category << endl;
                found = true;
            }
            current = current->next;
        }
    }
    if (!found) {
        return false;
    }
    return true;
}

void FacilitiesHash::displayFacilities() const {
    for (int i = 0; i < tableSize; i++) {
        facility* current = table[i];
        while (current != nullptr) {
            cout << "Facility ID: " << current->id << "| Name: " << current->name << "| Building: " << current->buildingName << "| Category: " << current->category << endl;
            current = current->next;
        }
    }
}
void FacilitiesHash::displayStats() const {
    cout << "Facilities Hash Table Statistics:" << endl;
    cout << "Table Size: " << tableSize << endl;
    cout << "Total Facilities: " << emptySlots << endl;
    cout << "Collisions: " << collisionCount << endl;
}

void FacilitiesHash::facilityCategoryReport() const {
    //gives a report of all the facilities in the hash table grouped by category and the number of facilities in each category along with the percentage of facilities in each category relative to the total number of facilities
    //create a map to store the category and the number of facilities in that category
    map<string, int> categoryCount;
    
    for (int i = 0; i < tableSize; i++) {
        facility* current = table[i];
        while (current != nullptr) {
            categoryCount[current->category]++;
            current = current->next;
        }
    }
    cout << "Facility Category Report:" << endl;
    for (const auto& pair : categoryCount) {
        cout << "Category: " << pair.first << " | Count: " << pair.second << " | Percentage: " << (static_cast<double>(pair.second) / emptySlots * 100) << "%" << endl;
    }
        cout << "Category: " << "total" << " | Count: " << emptySlots << " | Percentage: " << 100 << "%" << endl;
    

}
