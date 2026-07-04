#include "historicalAVL.h"
#include <fstream>

// constructor
HistoricalAVL::HistoricalAVL() { root = nullptr; }

// utility functions
int HistoricalAVL::getHeight(AVLNode* node) { return node ? node->height : 0; }

int HistoricalAVL::getBalance(AVLNode* node) { return node ? getHeight(node->left) - getHeight(node->right) : 0; }

AVLNode* HistoricalAVL::rightRotate(AVLNode* y)
{
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = maxValue(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = maxValue(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

AVLNode* HistoricalAVL::leftRotate(AVLNode* x)
{
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = maxValue(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = maxValue(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

// insert node
AVLNode* HistoricalAVL::insertNode(AVLNode* node, HistoricalIncident inc)
{
    if (!node)
    {
        AVLNode* newNode = new AVLNode;
        newNode->data = inc;
        newNode->left = newNode->right = nullptr;
        newNode->height = 1;
        return newNode;
    }

    if (inc.id < node->data.id)
        node->left = insertNode(node->left, inc);
    else if (inc.id > node->data.id)
        node->right = insertNode(node->right, inc);
    else
        return node; // duplicate IDs not allowed

    node->height = 1 + maxValue(getHeight(node->left), getHeight(node->right));
    int balance = getBalance(node);

    // rotations
    if (balance > 1 && inc.id < node->left->data.id)
        return rightRotate(node);
    if (balance < -1 && inc.id > node->right->data.id)
        return leftRotate(node);
    if (balance > 1 && inc.id > node->left->data.id)
    {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (balance < -1 && inc.id < node->right->data.id)
    {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

// public insert
void HistoricalAVL::insert(HistoricalIncident inc) { root = insertNode(root, inc); }

// in-order traversal for report
void HistoricalAVL::inOrder(AVLNode* node)
{
    if (!node)
        return;
    inOrder(node->left);
    cout << "ID: " << node->data.id
        << ", Type: " << node->data.type
        << ", Location: " << node->data.location
        << ", Urgency: " << node->data.urgency
        << ", Closed: " << node->data.timeClosed
        << ", Response: " << node->data.responseTime << " mins\n";
    inOrder(node->right);
}

void HistoricalAVL::displayReport()
{
    cout << "\n--- Historical Incident Report ---\n";
    inOrder(root);
}

// private recursive helper
AVLNode* HistoricalAVL::searchByID(AVLNode* node, const std::string& id)
{
    if (!node)
        return nullptr;  // not found

    if (id == node->data.id)
        return node;     // found
    else if (id < node->data.id)
        return searchByID(node->left, id);   // go left
    else
        return searchByID(node->right, id);  // go right
}

// public wrapper
AVLNode* HistoricalAVL::searchByID(const std::string& id)
{
    return searchByID(root, id);
}

// file I/O
void HistoricalAVL::saveToFile(const string &filename)
{
    ofstream fout(filename);
    if (!fout) return;

    // simple in-order traversal for saving
    struct StackNode { AVLNode* node; bool visited; };
    StackNode stack[100];
    int top = -1;
    AVLNode* curr = root;

    while (curr || top != -1)
    {
        while (curr)
        {
            stack[++top] = { curr, false };
            curr = curr->left;
        }
        StackNode sn = stack[top--];
        curr = sn.node;
        fout << curr->data.id << "," << curr->data.type << "," << curr->data.location
            << "," << curr->data.urgency << "," << curr->data.timeClosed
            << "," << curr->data.responseTime << "\n";
        curr = curr->right;
    }

    fout.close();
}

void HistoricalAVL::loadFromFile(const string &filename)
{
    ifstream fin(filename);
    if (!fin) return;
    string line;
    while (getline(fin, line))
    {
        HistoricalIncident inc;
        size_t pos = 0;
        string token[6];
        int idx = 0;
        while ((pos = line.find(",")) != string::npos && idx < 5)
        {
            token[idx++] = line.substr(0, pos);
            line.erase(0, pos + 1);
        }
        token[5] = line;
        inc.id = token[0];
        inc.type = token[1];
        inc.location = token[2];
        inc.urgency = stoi(token[3]);
        inc.timeClosed = token[4];
        inc.responseTime = stod(token[5]);
        insert(inc);
    }
    fin.close();
}
