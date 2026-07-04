#include "DispatchSystem.h"
#include"taskQueue.h"
#include <iostream>
#include <fstream>
using namespace std;

DispatchSystem::DispatchSystem() {}

void DispatchSystem::updateIncidentsFile()
{
    ofstream fout("incidents.txt");
    if (!fout)
    {
        cout << "Error opening incidents.txt\n";
        return;
    }

    for (int i = 0; i < incidents.getSize(); i++)
    {
        Incident inc = incidents.getIncident(i);  
        fout << inc.id << "," << inc.location << "," << inc.type << ","
            << inc.urgency << "," << inc.status << "\n";
    }

    fout.close();
}

// log new incident
void DispatchSystem::logIncident(Incident inc)
{
    incidents.insertIncident(inc);
    cout << "Incident logged: " << inc.id << endl;

    updateIncidentsFile();    //  rewrite file 
}

// dispatch next incident
void DispatchSystem::dispatchNextIncident(string vehicleType)
{
    if (incidents.isEmpty())
    {
        cout << "No pending incidents to dispatch.\n";
        return;
    }

    cout << "\n--- Dispatching Next Incident ---\n";

    // remove top incident and get it
    Incident inc = incidents.extractMin();

    Vehicle* veh = cityMap.BFSProximity(inc.location, vehicles, vehicleType);

    if (veh == nullptr)
    {
        incidents.insertIncident(inc);
        cout << "No available vehicle of type " << vehicleType << " found. Incident re-queued.\n";
        return;
    }

    vehicles.updateVehicle(veh->id, "EnRoute", inc.location);

    cout << "Dispatched vehicle " << veh->id << " (" << veh->type << ") to incident "
        << inc.id << " at " << inc.location << ".\n";

    // SAFE concatenation
    commandLog.push(
        string("Dispatched ") + veh->id +
        " to incident " + inc.id
    );

    updateIncidentsFile();
}


// resolve incident
void DispatchSystem::resolveIncident(string incidentID, string vehicleID,
    string type, string location, int urgency,
    string timeClosed, double responseTime)
{
    cout << "\n--- Resolving Incident " << incidentID << " ---\n";

    Vehicle* v = vehicles.searchVehicle(vehicleID);
    if (v)
        vehicles.updateVehicle(vehicleID, "Available", v->location);

    // SAFE concatenation
    commandLog.push(
        string("Resolved incident ") + incidentID +
        " with vehicle " + vehicleID
    );

    HistoricalIncident hInc = { incidentID, type, location, urgency, timeClosed, responseTime };
    historicalRecords.insert(hInc);
    historicalRecords.saveToFile("historical.txt");
    taskQueue.enqueue("Check vehicle " + vehicleID);

    // remove resolved incident from heap
    IncidentMinHeap newHeap(100);
    while (!incidents.isEmpty())
    {
        Incident temp = incidents.getMin();
        incidents.extractMin();
        if (temp.id != incidentID)
            newHeap.insertIncident(temp);
    }
    incidents = newHeap;

    updateIncidentsFile();

    cout << "Incident " << incidentID << " resolved and recorded.\n";
}


// vehicle management
void DispatchSystem::addVehicle(string id, string type, string location, string status)
{
    vehicles.insertVehicle(id, type, location, status, false);
}

void DispatchSystem::updateVehicle(string id, string newStatus, string newLocation)
{
    vehicles.updateVehicle(id, newStatus, newLocation);
}

void DispatchSystem::removeVehicle(string id)
{
    vehicles.removeVehicle(id);
}

// city map management
void DispatchSystem::addLocation(string loc)
{
    cityMap.addLocation(loc);
}

void DispatchSystem::removeLocation(string loc)
{
    cityMap.removeLocation(loc);
}

void DispatchSystem::addRoad(string u, string v, double w)
{
    cityMap.addRoad(u, v, w);
}

void DispatchSystem::removeRoad(string u, string v)
{
    cityMap.removeRoad(u, v);
}

// administration
void DispatchSystem::viewTasks()
{
    taskQueue.view();
}

void DispatchSystem::viewCommandHistory()
{
    commandLog.displayAll();  
}


// generate historical report
void DispatchSystem::generateHistoricalReport()
{
    historicalRecords.displayReport();
}

// save/load system state
void DispatchSystem::saveSystemState()
{
    vehicles.saveToFile("vehicles.txt");
    incidents.saveToFile("incidents.txt");
    cityMap.saveGraphToFile("graph.txt");

    cout << "System state saved successfully.\n";
}

void DispatchSystem::loadSystemState()
{
    historicalRecords.loadFromFile("historical.txt");
    vehicles.loadFromFile("vehicles.txt");
    incidents.loadFromFile("incidents.txt");
    cityMap.loadGraphFromFile("graph.txt");

    cout << "System state loaded successfully.\n";
}

// wrapper to process next task in TaskQueue
void DispatchSystem::processNextTask()
{
    taskQueue.processNext();
}

void DispatchSystem::displayCityMap()
{
    cityMap.displayGraph();
}
