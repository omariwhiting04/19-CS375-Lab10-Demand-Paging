#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
#include "Process.h"

enum Policy { FCFS, RR, PRIORITY, MFQ };

class Scheduler {
public:
    Policy policy;
    int quantum;

    Scheduler(Policy p, int q = 4) {
        policy = p;
        quantum = q;
    }

    void schedule(std::vector<Process*>& processes) {
        if (policy == FCFS) {
            std::cout << "Scheduling using FCFS...\n";
            for (auto* p : processes)
                std::cout << "Process " << p->pid << " -> Priority " << p->priority << std::endl;
        }
        else if (policy == PRIORITY) {
            std::cout << "Scheduling using Priority...\n";
            std::sort(processes.begin(), processes.end(),
                [](Process* a, Process* b) { return a->priority > b->priority; });
        }
        else if (policy == RR) {
            std::cout << "Scheduling using Round Robin (Quantum=" << quantum << ")...\n";
        }
        else if (policy == MFQ) {
            std::cout << "Scheduling using Multi-Level Feedback Queue...\n";
        }
    }
};

#endif
