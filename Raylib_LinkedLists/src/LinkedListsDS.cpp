#include "LinkedListsDS.h"
#include "raylib.h"
#include <iostream>

// --- Constructor ---
LinkedListsDS::LinkedListsDS() {
    // Create a simple linked list
    head = new Node(10);
    head->next = new Node(20);
    head->next->next = new Node(30);
    head->next->next->next = new Node(40);

    selectedNode = head;
}

// --- Destructor ---
LinkedListsDS::~LinkedListsDS() {

    Node* current = head;
    while (current) {
        Node* temp = current;
        current = current->next;
        delete temp;
    }
}

// --- Update: handle keyboard input ---
void LinkedListsDS::Update() {
    if (!selectedNode){
        selectedNode = head;
    };

    // Move selection right with wrap-around
    if (IsKeyPressed(KEY_RIGHT)) {
        if (selectedNode && selectedNode->next) selectedNode = selectedNode->next;
        else selectedNode = head; // wrap to head
    }

    // insert node after selected
    if (IsKeyPressed(KEY_I)) {
        InsertAfterSelected(selectedNode->value + 5);
    }

    // delete selected node
    if (IsKeyPressed(KEY_D) && selectedNode) {
        DeleteSelected();
    }

    // insert at HEAD
    if (IsKeyPressed(KEY_H)) {
    InsertAtHead(selectedNode ? selectedNode->value + 5 : 10);
}

}

// --- Draw: render linked list ---
void LinkedListsDS::Draw() {
    
    // Ensure the window exists and the list is valid
    if (!head) {
    DrawText("HEAD -> NULL (list is empty)", 150, 250, 20, RED);
    }

    // Use default font (safe after InitWindow())
    Font font = GetFontDefault();

    // --- Instructions at the top ---
    Vector2 pos = {50, 40};
    Vector2 title = {100, 20};
    float fontSize = 15;
    float titleFontSize = 25;
    float lineSpacing = 15;

    DrawTextEx(font, "Linked List", title, titleFontSize, 2, BLACK);
    pos.y += fontSize + lineSpacing;

    DrawTextEx(font, "Use RIGHT arrow to move to next node.", pos, fontSize, 2, BLACK);
    pos.y += fontSize + lineSpacing;

    DrawTextEx(font, "After last node, RIGHT wraps to head.", pos, fontSize, 2, BLACK);
    pos.y += fontSize + lineSpacing;

    DrawTextEx(font, "Press D to delete selected node.", pos, fontSize, 2, BLACK);
    pos.y += fontSize + lineSpacing;

    DrawTextEx(font, "Press I to insert a node after selected.", pos, fontSize, 2, BLACK);
    pos.y += fontSize + lineSpacing;

    DrawTextEx(font, "Press H to insert a new node at Head.", pos, fontSize, 2, BLACK);
    pos.y += fontSize + lineSpacing;

    // --- Draw the linked list nodes ---
    Node* current = head;
    int x = 80;
    int y = 300;

    while (current) {
        // Draw node circle (red if selected)
        Color color = (current == selectedNode) ? RED : WHITE;
        DrawCircle(x, y, 30, color);

        // Draw value text safely
        std::string valueStr = std::to_string(current->value);
        DrawText(valueStr.c_str(), x - 10, y - 10, 20, BLACK);

        // Draw connecting line + arrow to next node
        if (current->next) {
            int startX = x + 30;
            int endX = x + 100 - 30;
            int arrowSize = 10;

            // Line
            DrawLine(startX, y, endX, y, BLACK);

            // Arrowhead
            DrawLine(endX, y, endX - arrowSize, y - arrowSize / 2, BLACK);
            DrawLine(endX, y, endX - arrowSize, y + arrowSize / 2, BLACK);
        }

        // Mark head
        if (current == head) {
        DrawText("HEAD", x - 20, y - 50, 15, BLUE);
        }

        x += 100;
        current = current->next;
    }

    // if(!head){
    //     DrawText("List is empty", 150, 250, 20, BLACK);
    // }
}


// --- Insert node after the selected node ---
void LinkedListsDS::InsertAfterSelected(int value) {
    if (!selectedNode) return;

    Node* newNode = new Node(value);
    newNode->next = selectedNode->next;
    selectedNode->next = newNode;
    selectedNode = newNode; // move selection to new node
}

// --- Insert new node at the head ---
void LinkedListsDS::InsertAtHead(int value) {
    Node* newNode = new Node(value);
    newNode->next = head;   // link new node to current head
    head = newNode;         // update head
    selectedNode = newNode; // optionally select the new head
}


// --- Delete the selected node ---
void LinkedListsDS::DeleteSelected() {
    if (!selectedNode) return;

    Node* prev = nullptr;
    Node* cur = head;

    // find previous node
    while (cur && cur != selectedNode) {
        prev = cur;
        cur = cur->next;
    }

    if (!cur) return; // should not happen

    // move selection to next if possible, else previous
    if (selectedNode->next) selectedNode = selectedNode->next;
    else selectedNode = prev;

    // unlink and delete
    if (prev) prev->next = cur->next;
    else head = cur->next; // deleting head

    delete cur;

    // If list is now empty
    if (!head) selectedNode = nullptr;
}
