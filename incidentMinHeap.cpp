
#include "incidentMinHeap.h"
#include"fstream"
// constructor
IncidentMinHeap::IncidentMinHeap(int cap)
{
    capacity = cap;
    size = 0;
    heapArray = new Incident[capacity];
}

// destructor
IncidentMinHeap::~IncidentMinHeap()
{
    delete[] heapArray;
}

// check if heap is empty
bool IncidentMinHeap::isEmpty()
{
    return size == 0;
}

// swap two incidents
void swap(Incident& a, Incident& b)
{
    Incident temp = a;
    a = b;
    b = temp;
}

// heapify up after insertion
void IncidentMinHeap::heapifyUp(int index)
{
    while (index != 0)
    {
        int parent = (index - 1) / 2;
        if (heapArray[parent].urgency > heapArray[index].urgency)
        {
            swap(heapArray[parent], heapArray[index]);
            index = parent;
        }
        else
            break;
    }
}

// heapify down after extraction
void IncidentMinHeap::heapifyDown(int index)
{
    int left, right, smallest;

    while (true)
    {
        left = 2 * index + 1;
        right = 2 * index + 2;
        smallest = index;

        if (left < size && heapArray[left].urgency < heapArray[smallest].urgency)
            smallest = left;
        if (right < size && heapArray[right].urgency < heapArray[smallest].urgency)
            smallest = right;

        if (smallest != index)
        {
            swap(heapArray[index], heapArray[smallest]);
            index = smallest;
        }
        else
            break;
    }
}

// insert a new incident

void IncidentMinHeap::insertIncident(Incident inc, bool silent)
{
    if (size == capacity)
    {
        if (!silent)
            cout << "Heap is full. Cannot insert new incident." << endl;
        return;
    }
    heapArray[size] = inc;
    size++;
    heapifyUp(size - 1);
    if (!silent)
        cout << "Incident inserted: " << inc.id << " with urgency " << inc.urgency << endl;
}
// extract minimum (highest priority) incident and return it
Incident IncidentMinHeap::extractMin()
{
    Incident empty; // default
    if (isEmpty())
    {
        cout << "Heap is empty. No pending incidents." << endl;
        return empty;
    }

    Incident minIncident = heapArray[0];

    // move last to root and heapify down
    heapArray[0] = heapArray[size - 1];
    size--;
    if (size > 0)
        heapifyDown(0);

    // no printing here ,printing will be done by caller when needed
    return minIncident;
}

//save
void IncidentMinHeap::saveToFile(string filename)
{
    ofstream fout(filename);
    if (!fout)
    {
        cout << "Error saving incidents.\n";
        return;
    }

    for (int i = 0; i < size; i++)
    {
        fout << heapArray[i].id << ","
            << heapArray[i].location << ","
            << heapArray[i].type << ","
            << heapArray[i].urgency << ","
            << heapArray[i].status << "\n";
    }

    fout.close();
}
//load
void IncidentMinHeap::loadFromFile(string filename)
{
    ifstream fin(filename);
    if (!fin) return;

    string line;
    while (getline(fin, line))
    {
        // strip \r so CRLF files don't corrupt tokens
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty()) continue;

        string token[5];
        int idx = 0;
        size_t pos;
        while ((pos = line.find(",")) != string::npos && idx < 4)
        {
            token[idx] = line.substr(0, pos);
            if (!token[idx].empty() && token[idx].back() == '\r')
                token[idx].pop_back();
            idx++;
            line.erase(0, pos + 1);
        }
        token[4] = line;
        if (!token[4].empty() && token[4].back() == '\r')
            token[4].pop_back();

        if (token[0].empty()) continue;

        Incident inc;
        inc.id = token[0];
        inc.location = token[1];
        inc.type = token[2];
        inc.urgency = stoi(token[3]);
        inc.status = token[4];

        insertIncident(inc, true); // silent insert
    }

    fin.close();
}
// display all incidents in heap
void IncidentMinHeap::displayHeap()
{
    if (isEmpty())
    {
        cout << "No pending incidents." << endl;
        return;
    }
    cout << "Pending Incidents in Heap: " << endl;
    for (int i = 0; i < size; i++)
    {
        cout << i + 1 << ". ID: " << heapArray[i].id
            << ", Type: " << heapArray[i].type
            << ", Location: " << heapArray[i].location
            << ", Urgency: " << heapArray[i].urgency
            << ", Status: " << heapArray[i].status << endl;
    }
}

int IncidentMinHeap::getSize()
{
    return size;
}

Incident IncidentMinHeap::getIncident(int index)
{

    if (index < 0 || index >= size)  // validate index
    {
        cout << "Invalid heap index!\n";
        return Incident(); // return empty/default Incident
    }
    return heapArray[index];  // return the incident at that position
}

Incident IncidentMinHeap::getMin()
{
    if (size == 0)
    {
        cout << "Heap is empty!\n";
        return Incident();  // return default incident
    }
    return heapArray[0];  // index 0 is the top of heap, not 1
}
