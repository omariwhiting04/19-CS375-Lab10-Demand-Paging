#ifndef PROCESS_H
#define PROCESS_H

#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <mutex>
#include <random>

class Process {
public:
    int pid;
    int priority;
    std::vector<int> memoryAccesses;
    std::vector<int> cpuBursts;
    int currentBurst;
    bool finished;
    std::mutex mtx;

    Process(int id, int prio, int numAccesses) {
        pid = id;
        priority = prio;
        finished = false;
        currentBurst = 0;

        std::default_random_engine gen(id);
        std::uniform_int_distribution<int> memDist(0, 255);
        std::uniform_int_distribution<int> burstDist(5, 20);

        for (int i = 0; i < numAccesses; i++) memoryAccesses.push_back(memDist(gen));
        for (int i = 0; i < 5; i++) cpuBursts.push_back(burstDist(gen));
    }

    int getNextAddress() {
        std::lock_guard<std::mutex> lock(mtx);
        if (memoryAccesses.empty()) return -1;
        int addr = memoryAccesses.front();
        memoryAccesses.erase(memoryAccesses.begin());
        return addr;
    }

    int getNextBurst() {
        std::lock_guard<std::mutex> lock(mtx);
        if (currentBurst >= cpuBursts.size()) return -1;
        return cpuBursts[currentBurst++];
    }
};

#endif
