#pragma once
#include <iostream>
#include <string>
using namespace std;

struct QueueNode
{
    string task; 
    QueueNode* next;
};

class TaskQueue
{
private:
    QueueNode* frontNode;
    QueueNode* rearNode;

public:
    TaskQueue();
    ~TaskQueue();
    void enqueue(string task); 
    void dequeue();             
    void view();                
    bool isEmpty();            
    void processNext();        
};
