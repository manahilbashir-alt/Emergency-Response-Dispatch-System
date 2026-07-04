// VehicleHashTable.cpp
#include "vehicleHashTable.h"
#include"fstream"
// constructor
VehicleHashTable::VehicleHashTable(int cap)
{
    capacity = cap;
    table = new Vehicle * [capacity];
    for (int i = 0; i < capacity; i++)
        table[i] = nullptr;
}

// destructor
VehicleHashTable::~VehicleHashTable()
{
    for (int i = 0; i < capacity; i++)
    {
        Vehicle* current = table[i];
        while (current)
        {
            Vehicle* temp = current;
            current = current->next;
            delete temp;
        }
    }
    delete[] table;
}

// simple hash function based on string characters
int VehicleHashTable::hashFunction(string key)
{
    int hash = 0;
    for (char c : key)
        hash += (int)c;
    return hash % capacity;
}

// insert a vehicle
void VehicleHashTable::insertVehicle(string id, string type, string location, string status, bool silent = false)
{
    int index = hashFunction(id);
    Vehicle* head = table[index];

    Vehicle* current = head;
    while (current)
    {
        if (current->id == id)
        {
            if (!silent)
                cout << "Vehicle " << id << " already exists in the system." << endl;
            return;
        }
        current = current->next;
    }

    Vehicle* newVehicle = new Vehicle;
    newVehicle->id = id;
    newVehicle->type = type;
    newVehicle->location = location;
    newVehicle->status = status;
    newVehicle->next = head;
    table[index] = newVehicle;

    if (!silent)
    {
        cout << "Vehicle inserted: " << id << " (" << type << ") at " << location << " [" << status << "]" << endl;
        displayAllVehicles();
        saveToFile("vehicles.txt");  // saves new vehicle immediately
    }
}


// search vehicle by ID
Vehicle* VehicleHashTable::searchVehicle(string id)
{
    int index = hashFunction(id);
    Vehicle* current = table[index];

    while (current)
    {
        if (current->id == id)
        {
            cout << "Vehicle found: " << current->id
                << " (" << current->type << "), Location: " << current->location
                << ", Status: " << current->status << endl;
            return current;
        }
        current = current->next;
    }
    cout << "Vehicle " << id << " not found." << endl;
    return nullptr;
}

// update vehicle status and location
void VehicleHashTable::updateVehicle(string id, string newStatus, string newLocation)
{
    Vehicle* vehicle = searchVehicle(id);
    if (!vehicle)
        return;

    vehicle->status = newStatus;
    vehicle->location = newLocation;

    cout << "Vehicle " << id << " updated: Location = " << newLocation
        << ", Status = " << newStatus << endl;
    saveToFile("vehicles.txt");  
}
void VehicleHashTable::removeVehicle(string id)
{
    int idx = hashFunction(id);
    Vehicle* temp = table[idx];
    Vehicle* prev = nullptr;

    while (temp)
    {
        if (temp->id == id)
        {
            if (prev)
                prev->next = temp->next;
            else
                table[idx] = temp->next;
            delete temp;
            cout << "Vehicle " << id << " removed.\n";
            saveToFile("vehicles.txt");  
            return;
        }
        prev = temp;
        temp = temp->next;
    
    }

    cout << "Vehicle " << id << " not found.\n";
}

Vehicle* VehicleHashTable::findVehicleNoPrint(const string& id)
{
    int idx = hashFunction(id);
    Vehicle* temp = table[idx];
    while (temp)
    {
        if (temp->id == id) return temp;
        temp = temp->next;
    }
    return nullptr;
}


//save 
void VehicleHashTable::saveToFile(string filename)
{
    
    ofstream fout(filename);
    if (!fout)
    {
        cout << "Error saving vehicles.\n";
        return;
    }

    for (int i = 0; i < capacity; i++)
    {
        Vehicle* v = table[i];
        while (v)
        {
            fout << v->id << ","
                << v->type << ","
                << v->location << ","
                << v->status << "\n";
            v = v->next;
        }
    }

    fout.close();
}
//load
void VehicleHashTable::loadFromFile(string filename)
{
    ifstream fin(filename);
    if (!fin)
    {
        cout << "No vehicles file found. Skipping load.\n";
        return;
    }

    string line;
    while (getline(fin, line))
    {
        // strip \r so CRLF files don't corrupt the last token
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty()) continue;

        string token[4];
        int idx = 0;
        size_t pos;

        while ((pos = line.find(",")) != string::npos && idx < 3)
        {
            token[idx] = line.substr(0, pos);
            if (!token[idx].empty() && token[idx].back() == '\r')
                token[idx].pop_back();
            idx++;
            line.erase(0, pos + 1);
        }
        token[3] = line;
        if (!token[3].empty() && token[3].back() == '\r')
            token[3].pop_back();

        if (token[0].empty()) continue;
        insertVehicle(token[0], token[1], token[2], token[3], true);
    }

    fin.close();
}

// display all vehicles
void VehicleHashTable::displayAllVehicles()
{
    cout << "All Vehicles in Hash Table:" << endl;
    for (int i = 0; i < capacity; i++)
    {
        Vehicle* current = table[i];
        if (current)
        {
            cout << "Bucket " << i << ":" << endl;
            while (current)
            {
                cout << " - ID: " << current->id
                    << ", Type: " << current->type
                    << ", Location: " << current->location
                    << ", Status: " << current->status << endl;
                current = current->next;
            }
        }
    }
}

int VehicleHashTable::getcapacity()
{
    return capacity;
}
Vehicle** VehicleHashTable::getTable()
{
    return table;
}