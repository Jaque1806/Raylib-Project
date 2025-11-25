#include "BSearchTreeDS.h"
#include "raylib.h"
#include <iostream>

BSearchTreeDS::BSearchTreeDS() {
    root = nullptr;
    selectedNode = nullptr;
    inputValue = 0;
}

BSearchTreeDS::~BSearchTreeDS() {
    deleteTree(root);
}

void debugInOrder(Node* node) {
    if (!node) return;
    debugInOrder(node->left);
    std::cout << node->value << " ";
    debugInOrder(node->right);
}

void BSearchTreeDS::deleteTree(Node* node) {
    if (!node) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

Node* BSearchTreeDS::insertRec(Node* node, int value) {
    if (!node) return new Node(value);

    // Highlight the current node
    selectedNode = node;

    // Pause for visualization (wait for user to press a key)
    while (!IsKeyPressed(KEY_SPACE)) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Press SPACE to step", 10, 110, 20, RED);
        Draw();  // draw the tree
        EndDrawing();
    }

    if (value < node->value) 
        node->left = insertRec(node->left, value);
    else node->right = insertRec(node->right, value);
    return node;
}

Node* BSearchTreeDS::findMin(Node* node) {
    while (node->left) node = node->left;
    return node;
}

Node* BSearchTreeDS::deleteRec(Node* node, int value) {
    if (!node) return nullptr;

    selectedNode = node; // highlight current node

    while (!IsKeyPressed(KEY_SPACE)) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Press SPACE to step", 10, 110, 20, RED);
        Draw();
        EndDrawing();
    
    }

    if (value < node->value) node->left = deleteRec(node->left, value);
    else if (value > node->value) node->right = deleteRec(node->right, value);
    else {
        // Node found
        // Case: no left child -> return right child (after deleting current node)
        if (!node->left) {
            Node* temp = node->right;
            delete node;
            return temp;
        }
        // Case: no right child -> return left child (after deleting current node)
        if (!node->right) {
            Node* temp = node->left;
            delete node;
            return temp;
        }
        // Case: two children -> replace value with inorder successor and delete successor
        Node* minNode = findMin(node->right);
        node->value = minNode->value;
        node->right = deleteRec(node->right, minNode->value);
    }
    return node;
}

void BSearchTreeDS::DebugPrintInOrder() {
    debugInOrder(root);
    std::cout << std::endl;
}

void BSearchTreeDS::Insert(int value) {
    root = insertRec(root, value);
    inputValue = 0;
}

void BSearchTreeDS::Delete(int value) {
    root = deleteRec(root, value);
    inputValue = 0;
}

void BSearchTreeDS::Update() {
    for (int i = 0; i <= 9; i++) {
        if (IsKeyPressed(KEY_ZERO + i)) inputValue = inputValue * 10 + i;
    }

    if (IsKeyPressed(KEY_I)) Insert(inputValue);
    if (IsKeyPressed(KEY_D)) Delete(inputValue);
    if (IsKeyPressed(KEY_C)) inputValue = 0; // clear input
}

void BSearchTreeDS::drawNode(Node* node, float x, float y, float spacingX, float spacingY) {
    if (!node) return;

    node->x = x;
    node->y = y;

    if (node->left) {
        DrawLine(x, y, x - spacingX, y + spacingY, BLACK);
        drawNode(node->left, x - spacingX, y + spacingY, spacingX / 1.5f, spacingY);
    }

    if (node->right) {
        DrawLine(x, y, x + spacingX, y + spacingY, BLACK);
        drawNode(node->right, x + spacingX, y + spacingY, spacingX / 1.5f, spacingY);
    }

    DrawCircle(x, y, 20, BLUE);
    DrawText(std::to_string(node->value).c_str(), x - 10, y - 10, 20, WHITE);

}

void BSearchTreeDS::Draw() {
    drawNode(root, 500, 200, 220, 80);

     // Show current number typed and instructions
    DrawText("Press I to Insert, D to Delete", 10, 20, 20, DARKGRAY);
    DrawText("Type 0-9 to enter number, C to clear", 10, 50, 20, DARKGRAY);
    DrawText(("Current Input: " + std::to_string(inputValue)).c_str(), 10, 80, 20, BLUE);
}
