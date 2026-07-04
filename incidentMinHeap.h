#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Incident
{
    string id;        
    string location;  
    string type;    
    int urgency;     
    string status;   
};

class IncidentMinHeap
{
private:
    Incident* heapArray;  
    int capacity;       
    int size;          

    void heapifyUp(int index); 
    void heapifyDown(int index);  

public:
    IncidentMinHeap(int cap = 100); 
    ~IncidentMinHeap();       

    void insertIncident(Incident inc, bool silent = false);
    Incident extractMin();  
    void displayHeap();                
    bool isEmpty();              


    void saveToFile(string filename);
    void loadFromFile(string filename);

    int getSize();               
    Incident getIncident(int index); 
    Incident getMin(); 

};

