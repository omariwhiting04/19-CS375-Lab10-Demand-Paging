#ifndef CPU_H
#define CPU_H

#include <iostream>
#include <thread>
#include <vector>
#include "Process.h"

class CPU {
public:
    std::vector<std::thread> threads;
    int cpuID;

    CPU(int id) { cpuID = id; }

    void runProcess(Process* p) {
        std::cout << "CPU " << cpuID << " running Process " << p->pid << std::endl;
        while (true) {
            int burst = p->getNextBurst();
            if (burst == -1) break;
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            std::cout << "Process " << p->pid << " executed burst " << burst << std::endl;
        }
        p->finished = true;
    }

    void execute(std::vector<Process*>& processes) {
        for (auto* p : processes)
            threads.emplace_back(&CPU::runProcess, this, p);

        for (auto& t : threads)
            t.join();
    }
};

#endif
