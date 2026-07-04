
#include "commandStack.h"

// constructor
CommandStack::CommandStack()
{
    topNode = nullptr;
}

// destructor
CommandStack::~CommandStack()
{
    while (!isEmpty())
    {
        pop();
    }
}

// check if stack is empty
bool CommandStack::isEmpty()
{
    return topNode == nullptr;
}

// push action onto stack
void CommandStack::push(string action)
{
    StackNode* newNode = new StackNode;
    newNode->action = action;
    newNode->next = topNode;
    topNode = newNode;
    cout << "Action pushed: " << action << endl;
}

// pop last action
void CommandStack::pop()
{
    if (isEmpty())
    {
        cout << "Stack is empty. Nothing to pop." << endl;
        return;
    }
    StackNode* temp = topNode;
    cout << "Action popped: " << topNode->action << endl;
    topNode = topNode->next;
    delete temp;
}

// peek top action
void CommandStack::peek()
{
    if (isEmpty())
    {
        cout << "Stack is empty. No actions to view." << endl;
        return;
    }
    cout << "Last action: " << topNode->action << endl;
}

//display full command history by traversing the entire stack
void CommandStack::displayAll()
{
    if (isEmpty())
    {
        cout << "No command history." << endl;
        return;
    }
    cout << "\n--- Command History (most recent first) ---\n";
    StackNode* current = topNode;
    int count = 1;
    while (current)
    {
        cout << count++ << ". " << current->action << endl;
        current = current->next;
    }
}
