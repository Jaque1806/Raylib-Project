#include "ArrayDS.h"
#include "raylib.h"
#include <iostream>
#include <vector>
#include <string>
#include <cstdlib> // stoi
#include <cctype>  // isdigit
using namespace std;

// Provide out-of-class definitions for constexpr (some toolchains require this)
constexpr int ArrayDS::CAPACITY;
constexpr int ArrayDS::EMPTY;

ArrayDS::ArrayDS() {

    array.assign(CAPACITY, EMPTY);  //all slots empty initially

    // sample initial array
    array[0] = 10;
    array[1] = 20;
    array[2] = 30;
    count = 3;

    selectedIndex = 0;
    inputBuffer = "";

    // Load fonts
    instructionFont = LoadFont("Anton-Regular.ttf");    // Instruction text
    if (instructionFont.texture.id == 0) std::cout << "Font failed to load!" << std::endl;
    numberFont = LoadFont("JetBrainsMono-Regular.ttf");        // Array numbers (monospaced)

}

ArrayDS::~ArrayDS() {
    UnloadFont(instructionFont);
    UnloadFont(numberFont);
}

// --- Helpers ---

bool ArrayDS::isFull() const {
    return count >= CAPACITY;
}

bool ArrayDS::isEmptySlot(int idx) const {
    if (idx < 0 || idx >= CAPACITY) return false;
    return array[idx] == EMPTY;
}

// Insert by overwriting the selected slot (C-style behavior)
void ArrayDS::InsertAtSelected(int value) {

    if (selectedIndex < 0) selectedIndex = 0;
    if (selectedIndex >= CAPACITY) selectedIndex = CAPACITY - 1;

    // If slot was empty, we increase count; if it had a value, we overwrite (no shift)
    if (isEmptySlot(selectedIndex)) {
        array[selectedIndex] = value;
        ++count;
    } else {
        array[selectedIndex] = value; // overwrite existing
    }
}

// Delete at selected index and shift left to compact
void ArrayDS::DeleteAtSelected() {
    
    if (selectedIndex < 0) selectedIndex = 0;
    if (selectedIndex >= CAPACITY) selectedIndex = CAPACITY - 1;

    if (!isEmptySlot(selectedIndex)) {
        array[selectedIndex] = EMPTY;
        --count;
        if (count < 0) count = 0;
    }
}

// --- Update & Draw ---

void ArrayDS::Update() {

    // Move selection left/right but clamp to [0, CAP-1]
    if (IsKeyPressed(KEY_RIGHT)) selectedIndex = std::min(selectedIndex + 1, CAPACITY - 1);
    if (IsKeyPressed(KEY_LEFT))  selectedIndex = std::max(selectedIndex - 1, 0);

    // typed characters
    int key = GetCharPressed();
    while (key > 0) {
        if ((key >= '0' && key <= '9') || (key == '-' && inputBuffer.empty()))
            inputBuffer.push_back((char)key);
        key = GetCharPressed();
    }

    // ENTER: insert/overwrite at selected slot
    if (IsKeyPressed(KEY_ENTER) && !inputBuffer.empty()) {
        try {
            int value = std::stoi(inputBuffer);
            InsertAtSelected(value);
        } catch (...) {
            // invalid input -> ignore
        }
        inputBuffer.clear();
    }

    // DELETE: mark selected slot empty (no shifting)
    if (IsKeyPressed(KEY_DELETE)) {
        DeleteAtSelected();
    }

}


void ArrayDS::Draw() {

    // Background instructions
    Vector2 pos = {50, 40};
    Vector2 title = {100, 20};
    float fontSize = 15;
    float titleFontSize = 25;
    float lineSpacing = 15;

    DrawTextEx(instructionFont, "Array", title, titleFontSize, 2, BLACK);
    pos.y += fontSize + lineSpacing;

    DrawTextEx(instructionFont, "Use LEFT/RIGHT to traverse.", pos, fontSize, 2, BLACK);
    pos.y += fontSize + lineSpacing;

    DrawTextEx(instructionFont, "Type a number and press ENTER to insert.", pos, fontSize, 2, BLACK);
    pos.y += fontSize + lineSpacing; 
    
    DrawTextEx(instructionFont, "Use DELETE to remove an element.", pos, fontSize, 2, BLACK);
    pos.y += fontSize + lineSpacing;

    // --- Input buffer ---
    DrawTextEx(instructionFont, "Input:", {50, 160}, 15, 2, BLACK);
    std::string shownInput = inputBuffer.empty() ? "<type here>" : inputBuffer;
    DrawTextEx(instructionFont, shownInput.c_str(), {110, 160}, 20, 2, VIOLET);

    // Draw array boxes
    const float startX = 50.0f;
    const float startY = 200.0f;
    const float boxW = 80.0f;
    const float boxH = 80.0f;

    for (int i = 0; i < CAPACITY; ++i) {
        float x = startX + i * (boxW);
        Rectangle rect = { x, startY, boxW, boxH };

        Color fill = isEmptySlot(i) ? LIGHTGRAY : SKYBLUE;
        if (i == selectedIndex) fill = (isEmptySlot(i) ? RAYWHITE : RED); // highlight selected slot differently if empty

        DrawRectangleRec(rect, fill);
        DrawRectangleLines((int)rect.x, (int)rect.y, (int)rect.width, (int)rect.height, BLACK);

        if (isEmptySlot(i)) {
            DrawTextEx(instructionFont, "<empty>", {rect.x + 8, rect.y + 30}, 16, 1, DARKGRAY);
        } else {
            std::string s = std::to_string(array[i]);
            DrawTextEx(instructionFont, s.c_str(), {rect.x + 12, rect.y + 26}, 24, 2, BLACK);
        }
    }

    // If array full -> show notice
    if (isFull()) {
        DrawTextEx(instructionFont, "Array is FULL (no insert possible).", {startX, startY + boxH + 30}, 18, 2, RED);
    }
}