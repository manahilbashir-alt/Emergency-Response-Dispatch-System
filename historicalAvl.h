#pragma once
#include <iostream>
#include <string>
#include <fstream>
using namespace std;

struct HistoricalIncident
{
    string id;
    string type;
    string location;
    int urgency;
    string timeClosed;
    double responseTime;
};

struct AVLNode
{
    HistoricalIncident data;
    AVLNode* left;
    AVLNode* right;
    int height;
};

class HistoricalAVL
{
private:
    AVLNode* root;

    int getHeight(AVLNode* node);
    int getBalance(AVLNode* node);
    AVLNode* rightRotate(AVLNode* y);
    AVLNode* leftRotate(AVLNode* x);
    AVLNode* insertNode(AVLNode* node, HistoricalIncident inc);
    void inOrder(AVLNode* node);
    AVLNode* searchByID(AVLNode* node, const string& id);
    int maxValue(int a, int b) { return (a > b) ? a : b; }

public:
    HistoricalAVL();
    void insert(HistoricalIncident inc);
    void displayReport();
    AVLNode* searchByID(const string& id);
    void saveToFile(const string& filename);
    void loadFromFile(const string& filename);
};
