#pragma once

#include "incidentMinHeap.h"
#include "vehicleHashTable.h"
#include "cityMapGraph.h"
#include "historicalAVL.h" 
#include "commandStack.h"
#include "taskQueue.h"
#include <string>
using namespace std;

class DispatchSystem
{
private:
    IncidentMinHeap incidents;
    VehicleHashTable vehicles;
    CityMapGraph cityMap;
    CommandStack commandLog;
    TaskQueue taskQueue;
    HistoricalAVL historicalRecords;

public:
    DispatchSystem();

    // incident management
    void updateIncidentsFile();
    void logIncident(Incident inc);
    void dispatchNextIncident(string vehicleType);

   
    void resolveIncident(string incidentID, string vehicleID, string type,
        string location, int urgency, string timeClosed,
        double responseTime);

    // vehicle management
    void addVehicle(string id, string type, string location, string status);
    void updateVehicle(string id, string newStatus, string newLocation);
    void removeVehicle(string id); // wrapper


    // city map management
    void addLocation(string loc);  // now string-based
    void removeLocation(string loc);
    void addRoad(string u, string v, double w);
    void removeRoad(string u, string v);

    // administration
    void viewTasks();
    void viewCommandHistory();

    // process next task
    void processNextTask();

    // generate historical report
    void generateHistoricalReport();

    // save/load system state
    void saveSystemState();
    void loadSystemState();


    // city map display
    void displayCityMap();


};
