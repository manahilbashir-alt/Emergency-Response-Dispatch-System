#include "taskQueue.h"

// constructor
TaskQueue::TaskQueue()
{
    frontNode = rearNode = nullptr;
}

// destructor
TaskQueue::~TaskQueue()
{
    while (!isEmpty())
        dequeue();
}

// check if queue is empty
bool TaskQueue::isEmpty()
{
    return frontNode == nullptr;
}

// enqueue task
void TaskQueue::enqueue(string task)
{
    QueueNode* newNode = new QueueNode;
    newNode->task = task;
    newNode->next = nullptr;

    if (isEmpty())
        frontNode = rearNode = newNode;
    else
    {
        rearNode->next = newNode;
        rearNode = newNode;
    }
    cout << "Task added: " << task << endl;
}

// dequeue task (process next)
void TaskQueue::dequeue()
{
    if (isEmpty())
    {
        cout << "Queue is empty. No tasks to process." << endl;
        return;
    }
    QueueNode* temp = frontNode;
    cout << "Processing task: " << frontNode->task << endl;
    frontNode = frontNode->next;
    if (frontNode == nullptr)
        rearNode = nullptr;
    delete temp;
}

// view all pending tasks
void TaskQueue::view()
{
    if (isEmpty())
    {
        cout << "No pending tasks." << endl;
        return;
    }
    cout << "Pending tasks: " << endl;
    QueueNode* current = frontNode;
    int count = 1;
    while (current != nullptr)
    {
        cout << count << ". " << current->task << endl;
        current = current->next;
        count++;
    }
}

// wrapper to process next task
void TaskQueue::processNext()
{
    if (isEmpty())
    {
        cout << "No tasks in queue.\n";
        return;
    }
    dequeue();
}
