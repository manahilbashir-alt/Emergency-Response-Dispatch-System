#pragma once
#include <string>
#include <iostream>
#include "vehicleHashTable.h"
using namespace std;

const int MAX_LOCATIONS = 100;

// adjacency list node
struct EdgeNode
{
    string vertex;
    double weight;
    EdgeNode* next;

    EdgeNode(string v, double w)
    {
        vertex = v;
        weight = w;
        next = nullptr;
    }
};

class CityMapGraph
{
private:
    string locations[MAX_LOCATIONS];
    EdgeNode* array[MAX_LOCATIONS];
    int locationCount;

    int getLocationIndex(const string& loc);
    bool silentMode;  


public:
    CityMapGraph();

    void addLocation(const string& loc);
    void removeLocation(const string& loc);

    void addRoad(const string& u, const string& v, double w = 1.0);
    void removeRoad(const string& u, const string& v);

    void displayGraph();
    Vehicle* BFSProximity(const string& start, VehicleHashTable& vehicles, const string& vehicleType);

    void saveGraphToFile(const string& filename);
    void loadGraphFromFile(const string& filename);

};
