#ifndef TWOLEVELPAGETABLE_H
#define TWOLEVELPAGETABLE_H

#include <iostream>
#include <unordered_map>

class TwoLevelPageTable {
    std::unordered_map<int, std::unordered_map<int, int>> outerTable;

public:
    int lookup(int outerPage, int innerPage) {
        if (outerTable.count(outerPage) && outerTable[outerPage].count(innerPage))
            return outerTable[outerPage][innerPage];
        std::cout << "PAGE FAULT at (" << outerPage << ", " << innerPage << ")\n";
        return -1;
    }

    void insert(int outerPage, int innerPage, int frame) {
        outerTable[outerPage][innerPage] = frame;
    }
};

#endif
