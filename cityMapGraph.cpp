#include "cityMapGraph.h"
#include"fstream"
CityMapGraph::CityMapGraph()
{
    locationCount = 0;
    for (int i = 0; i < MAX_LOCATIONS; i++)
        array[i] = nullptr;
    silentMode = false;  // default = normal mode
}

// return index of a location, -1 if not found
int CityMapGraph::getLocationIndex(const string& loc)
{
    for (int i = 0; i < locationCount; i++)
        if (locations[i] == loc)
            return i;
    return -1;
}

// add a new location
void CityMapGraph::addLocation(const string& loc)
{
    if (getLocationIndex(loc) != -1)
    {
        if (!silentMode)
            cout << "Location '" << loc << "' already exists.\n";
        return;
    }
    if (locationCount >= MAX_LOCATIONS)
    {
        if (!silentMode)
            cout << "Maximum locations reached.\n";
        return;
    }

    locations[locationCount] = loc;
    array[locationCount] = nullptr;
    locationCount++;

    if (!silentMode)
    {
        cout << "Location '" << loc << "' added.\n";
        saveGraphToFile("graph.txt");
    }

}

// remove a location and its edges
void CityMapGraph::removeLocation(const string& loc)
{
    int idx = getLocationIndex(loc);
    if (idx == -1)
    {
        cout << "Location '" << loc << "' does not exist.\n";
        return;
    }

    // remove all edges pointing to loc
    for (int i = 0; i < locationCount; i++)
    {
        EdgeNode* temp = array[i];
        EdgeNode* prev = nullptr;

        while (temp)
        {
            if (temp->vertex == loc)
            {
                if (prev)
                    prev->next = temp->next;
                else
                    array[i] = temp->next;

                delete temp;
                break;
            }
            prev = temp;
            temp = temp->next;
        }
    }

    // remove all edges originating from loc
    EdgeNode* temp = array[idx];
    while (temp)
    {
        EdgeNode* del = temp;
        temp = temp->next;
        delete del;
    }

    // shift everything after idx
    for (int i = idx; i < locationCount - 1; i++)
    {
        locations[i] = locations[i + 1];
        array[i] = array[i + 1];
    }

    locationCount--;
    cout << "Location '" << loc << "' removed.\n";
    saveGraphToFile("graph.txt");

}

// add road between u and v
void CityMapGraph::addRoad(const string& u, const string& v, double w)
{
    int i = getLocationIndex(u);
    int j = getLocationIndex(v);

    if (i == -1 || j == -1)
    {
        if (!silentMode)
            cout << "One or both locations do not exist.\n";
        return;
    }

    EdgeNode* temp = array[i];
    while (temp)
    {
        if (temp->vertex == v)
        {
            if (!silentMode)
                cout << "Road already exists between '" << u << "' and '" << v << "'.\n";
            return;
        }
        temp = temp->next;
    }

    EdgeNode* new1 = new EdgeNode(v, w);
    new1->next = array[i];
    array[i] = new1;

    EdgeNode* new2 = new EdgeNode(u, w);
    new2->next = array[j];
    array[j] = new2;

    if (!silentMode)
    {
        cout << "Road added between '" << u << "' and '" << v << "' with weight " << w << ".\n";
        saveGraphToFile("graph.txt");
    }
}

// remove road between u and v
void CityMapGraph::removeRoad(const string& u, const string& v)
{
    int i = getLocationIndex(u);
    int j = getLocationIndex(v);

    if (i == -1 || j == -1)
    {
        cout << "One or both locations do not exist.\n";
        return;
    }

    // remove v from u's list
    EdgeNode* temp = array[i];
    EdgeNode* prev = nullptr;
    while (temp)
    {
        if (temp->vertex == v)
        {
            if (prev) prev->next = temp->next;
            else array[i] = temp->next;

            delete temp;
            break;
        }
        prev = temp;
        temp = temp->next;
    }

    // remove u from v's list
    temp = array[j];
    prev = nullptr;
    while (temp)
    {
        if (temp->vertex == u)
        {
            if (prev) prev->next = temp->next;
            else array[j] = temp->next;

            delete temp;
            break;
        }
        prev = temp;
        temp = temp->next;
    }

    cout << "Road removed between '" << u << "' and '" << v << "'.\n";
    saveGraphToFile("graph.txt");

}

// show graph
void CityMapGraph::displayGraph()
{
    cout << "City Map Graph:\n";
    for (int i = 0; i < locationCount; i++)
    {
        cout << locations[i] << " -> ";
        EdgeNode* temp = array[i];
        while (temp)
        {
            cout << temp->vertex << "(" << temp->weight << ") ";
            temp = temp->next;
        }
        cout << endl;
    }
}

// manual BFS to find nearest available vehicle
Vehicle* CityMapGraph::BFSProximity(const string& start, VehicleHashTable& vehicles, const string& vehicleType)
{
    int startIdx = getLocationIndex(start);
    if (startIdx == -1)
    {
        return nullptr;
    }

    bool visited[MAX_LOCATIONS] = { false };
    int queue[MAX_LOCATIONS];
    int front = 0, rear = 0;

    queue[rear++] = startIdx;
    visited[startIdx] = true;

    while (front < rear)
    {
        int u = queue[front++];

        // check vehicles at this location
        Vehicle** table = vehicles.getTable();
        int cap = vehicles.getcapacity();
        for (int i = 0; i < cap; i++)
        {
            Vehicle* v = table[i];
            while (v)
            {
                if (v->location == locations[u] &&
                    v->type == vehicleType &&
                    v->status == "Available")
                {
                    // return pointer to the first available vehicle found
                    return v;
                }
                v = v->next;
            }
        }

        // enqueue neighbors
        EdgeNode* temp = array[u];
        while (temp)
        {
            int vIdx = getLocationIndex(temp->vertex);
            if (vIdx != -1 && !visited[vIdx])
            {
                visited[vIdx] = true;
                if (rear >= MAX_LOCATIONS)
                {
                    cout << "Queue overflow!\n";
                    break;
                }
                queue[rear++] = vIdx;
            }
            temp = temp->next;
        }
    }

    return nullptr; // none found
}


void CityMapGraph::saveGraphToFile(const string& filename)
{
    ofstream fout(filename.c_str());
    if (!fout)
    {
        cout << "Error opening file for saving graph.\n";
        return;
    }

    // Save number of locations
    fout << locationCount << "\n";

    // Save location names
    for (int i = 0; i < locationCount; i++)
        fout << locations[i] << "\n";

    // Count edges (store each undirected edge only once)
    int edgeCount = 0;
    for (int i = 0; i < locationCount; i++)
    {
        EdgeNode* temp = array[i];
        while (temp)
        {
            int j = getLocationIndex(temp->vertex);
            if (j > i)
                edgeCount++;
            temp = temp->next;
        }
    }

    fout << edgeCount << "\n";

    // Save edges u v weight
    for (int i = 0; i < locationCount; i++)
    {
        EdgeNode* temp = array[i];
        while (temp)
        {
            int j = getLocationIndex(temp->vertex);
            if (j > i)
                fout << locations[i] << " " << temp->vertex << " " << temp->weight << "\n";

            temp = temp->next;
        }
    }

    fout.close();
   // cout << "Graph saved successfully to " << filename << endl;
}
void CityMapGraph::loadGraphFromFile(const string& filename)
{
    silentMode = true;  // suppress prints and file saving

    ifstream fin(filename.c_str());
    if (!fin)
    {
        silentMode = false;
        return;
    }

    locationCount = 0;
    for (int i = 0; i < MAX_LOCATIONS; i++)
    {
        locations[i] = "";
        array[i] = nullptr;
    }

    int locCount;
    fin >> locCount;
    fin.ignore(1000, '\n');  // consume remainder of that line

    string loc;
    for (int i = 0; i < locCount; i++)
    {
        getline(fin, loc);
        //strip \r from CRLF files
        if (!loc.empty() && loc.back() == '\r') loc.pop_back();
        if (!loc.empty()) addLocation(loc);
    }

    int edgeCount;
    fin >> edgeCount;
    fin.ignore(1000, '\n');  //consume remainder of that line

    string u, v;
    double w;

    for (int i = 0; i < edgeCount; i++)
    {
        string edgeLine;
        getline(fin, edgeLine);
        // FIX Bug5: strip \r
        if (!edgeLine.empty() && edgeLine.back() == '\r') edgeLine.pop_back();
        if (edgeLine.empty()) { i--; continue; }
        size_t p1 = edgeLine.find(' ');
        size_t p2 = edgeLine.find(' ', p1 + 1);
        if (p1 == string::npos || p2 == string::npos) continue;
        u = edgeLine.substr(0, p1);
        v = edgeLine.substr(p1 + 1, p2 - p1 - 1);
        w = stod(edgeLine.substr(p2 + 1));
        addRoad(u, v, w);
    }

    fin.close();

    silentMode = false;  // back to normal mode
}
