#pragma once
#include "raylib.h"

struct Node {
    int value;
    Node* next = nullptr;

    Node(int v, Node* n = nullptr) : value(v), next(n) {}
};

class LinkedListsDS {
public:
    LinkedListsDS();
    ~LinkedListsDS();

    void Update();
    void Draw();

    void InsertAfterSelected(int value);
    void InsertAtHead(int value);
    void DeleteSelected();

private:
    Node* head = nullptr;
    Node* selectedNode = nullptr;

    Font font;
};
