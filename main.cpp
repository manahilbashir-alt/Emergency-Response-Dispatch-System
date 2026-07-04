#include "DispatchSystem.h"
#include <iostream>
using namespace std;

int main()
{
    DispatchSystem system;
    system.loadSystemState();    // load previous state

    int choice;
    do
    {
        cout << "==============================================================\n";
        cout << "1. Log New Incident\n";
        cout << "2. Dispatch Next Incident\n";
        cout << "3. Resolve Incident\n";
        cout << "4. Add Vehicle\n";
        cout << "5.Remove Vehicle\n";
        cout << "6. Update Vehicle\n";
        cout << "7. Add Location\n";
        cout << "8. Add Road\n";
        cout << "9. Remove Location\n";
        cout << "10. View Task Queue\n";
        cout << "11. Process Next Task\n";
        cout << "12. Review Command History\n";
        cout << "13. Generate Historical Report\n";
        cout << "14. Save & Exit\n";

        cout << "Enter choice: ";
        cin >> choice;
        cout << "==============================================================\n";
        switch (choice)
        {
        case 1:
        {
            Incident inc;
            cout << "Enter IncidentID, Location (name), Type, Urgency (1-5): ";
            cin >> inc.id >> inc.location >> inc.type >> inc.urgency;
            inc.status = "Pending";
            system.logIncident(inc);
            break;
        }
        case 2:
        {
            string vehicleType;

            cin.clear();                // clear fail bits
            cin.ignore(1000, '\n');     // delete leftover garbage

            cout << "Enter vehicle type (max 20 chars): ";
            getline(cin, vehicleType); 

            if (vehicleType.length() > 20)
                vehicleType = vehicleType.substr(0, 20);

            system.dispatchNextIncident(vehicleType);
            break;
        }



        case 3:
        {
            string incID, vehID, type, loc, timeClosed;
            int urgency;
            double responseTime;

            cout << "Enter IncidentID, VehicleID, Type, Location, Urgency, TimeClosed, ResponseTime: ";
            cin >> incID >> vehID >> type >> loc >> urgency >> timeClosed >> responseTime;

            system.resolveIncident(incID, vehID, type, loc, urgency, timeClosed, responseTime);
            break;
        }

        case 4:
        {
            string id, type, loc, status;
            cout << "Enter VehicleID, Type, Location, Status: ";
            cin >> id >> type >> loc >> status;
            system.addVehicle(id, type, loc, status);
            break;
        }
        case 5: 
        {
            string id;
            cout << "Enter Vehicle ID to remove: ";
            cin >> id;
            system.removeVehicle(id);
            break;
        }
        case 6:
        {
            string id, status, loc;
            cout << "Enter VehicleID, NewStatus, NewLocation: ";
            cin >> id >> status >> loc;
            system.updateVehicle(id, status, loc);
            break;
        }
        

        case 7:
        {
            string loc;
            cout << "Enter Location Name to add: ";
            cin >> loc;
            system.addLocation(loc);
            break;
        }
        case 8:
        {
            string u, v;
            double w;
            cout << "Enter road (Location1 Location2 Weight): ";
            cin >> u >> v >> w;
            system.addRoad(u, v, w);
            break;
        }
        case 9:
        {
            string loc;
            cout << "Enter Location Name to remove: ";
            cin >> loc;
            system.removeLocation(loc);
            break;
        }

      
        case 10:
            system.viewTasks();
            break;
        case 11:
            system.processNextTask();
            break;

        case 12:
            system.viewCommandHistory();
            break;
        case 13:
            system.generateHistoricalReport();
            break;
        case 14:
            system.saveSystemState();
            cout << "Exiting system. Goodbye!\n";
            break;
       
        default:
            cout << "Invalid choice.\n";
            break;
        }

    } while (choice != 14);

    return 0;
}
