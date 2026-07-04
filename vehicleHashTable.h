#pragma once



#include <iostream>
#include <string>
using namespace std;

struct Vehicle
{
    string id;
    string type;
    string location;
    string status;
    Vehicle* next;

    Vehicle()
    {
        id = "";
        type = "";
        location = "";
        status = "";
        next = nullptr;
    }
};

class VehicleHashTable
{
private:
    int capacity;    
    Vehicle** table;      // array of pointers to linked lists (chaining)

    int hashFunction(string key); 

public:
    VehicleHashTable(int cap = 10); 
    ~VehicleHashTable(); 

    void insertVehicle(string id, string type, string location, string status,bool load);
    Vehicle* searchVehicle(string id);
    void updateVehicle(string id, string newStatus, string newLocation);
    void removeVehicle(string id);
    Vehicle* findVehicleNoPrint(const string& id);



    void displayAllVehicles();
    void saveToFile(string filename);
    void loadFromFile(string filename);

    int getcapacity();
    Vehicle** getTable();

   
};

