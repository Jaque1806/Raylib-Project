#pragma once
#include <vector>

struct Node {
    int value;
    Node* left;
    Node* right;
    float x, y; // Position for visualization

    Node(int v) : value(v), left(nullptr), right(nullptr), x(0), y(0) {}
};

class BSearchTreeDS {

public:
    BSearchTreeDS();
    ~BSearchTreeDS();

    void Insert(int value);
    void Delete(int value);
    void Update(); // handle keyboard input
    void Draw();   // draw tree on screen
    void DebugPrintInOrder();

private:
    Node* root;
    Node* selectedNode; // for highlighting traversal
    int inputValue; 

    std::vector<Node*> highlightQueue; // <-- add this

    Node* insertRec(Node* node, int value);
    Node* deleteRec(Node* node, int value);
    Node* findMin(Node* node);
    void drawNode(Node* node, float x, float y, float spacingX, float spacingY);
    void deleteTree(Node* node);
};
