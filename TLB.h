#ifndef TLB_H
#define TLB_H

#include <iostream>
#include <unordered_map>
#include <list>

class TLB {
    int capacity;
    std::list<int> lruList;
    std::unordered_map<int, int> pageTable;

public:
    TLB(int size) : capacity(size) {}

    int lookup(int pageNumber) {
        if (pageTable.find(pageNumber) == pageTable.end()) {
            std::cout << "TLB MISS for page " << pageNumber << std::endl;
            return -1;
        }
        lruList.remove(pageNumber);
        lruList.push_front(pageNumber);
        std::cout << "TLB HIT for page " << pageNumber << std::endl;
        return pageTable[pageNumber];
    }

    void insert(int pageNumber, int frameNumber) {
        if (pageTable.size() >= capacity) {
            int lru = lruList.back();
            lruList.pop_back();
            pageTable.erase(lru);
        }
        pageTable[pageNumber] = frameNumber;
        lruList.push_front(pageNumber);
    }
};

#endif
