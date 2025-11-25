#pragma once
#include <vector>
#include <string>
#include "raylib.h"

class ArrayDS {
public:
    ArrayDS();
    ~ArrayDS();
    void Update();
    void Draw();

private:

    static constexpr int CAPACITY = 8;
    static constexpr int EMPTY = INT_MIN;

    std::vector<int> array; //fixed-size storage (size = CAPACITY)
    int selectedIndex;      //currently highlighted index
    int count;              //number of occupied slots
    std::string inputBuffer;//typed number buffer

    Font instructionFont;  // Font for instructions
    Font numberFont;       // Font for array numbers

    // Helpers
    bool isFull() const;
    bool isEmptySlot(int idx) const;

    void InsertAtSelected(int value);   //write/overwrite at selected slot
    void DeleteAtSelected();            //mark selected slot EMPTY(no shifting)
};
