#pragma once

#include <iostream>
#include <string>
using namespace std;

// node for stack
struct StackNode
{
    string action; // action description
    StackNode* next;
};

class CommandStack
{
private:
    StackNode* topNode;

public:
    CommandStack();            
    ~CommandStack();         
    void push(string action);
    void pop();               
    void peek();
    void displayAll(); 
    bool isEmpty();             
};

