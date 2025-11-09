#include <iostream>
#include <thread>
#include <vector>
#include "Process.h"
#include "CPU.h"
#include "Scheduler.h"
#include "TLB.h"
#include "TwoLevelPageTable.h"
#include "Clock.h"
#include "Logger.h"

int main() {
    std::cout << "=== Virtual Memory & CPU Simulation ===\n";

    // Initialize logger
    Logger logger;

    // Create sample processes
    Process p1(1, 2, 8);
    Process p2(2, 1, 8);
    std::vector<Process*> processes = { &p1, &p2 };

    // Scheduler setup
    Scheduler sched(FCFS);
    sched.schedule(processes);

    // CPU simulation
    CPU cpu(0);
    cpu.execute(processes);

    // Virtual Memory components
    TLB tlb(4);
    TwoLevelPageTable table;
    Clock clock(3);

    // Access pattern that mixes faults, hits, and misses
    std::vector<int> accesses = {0, 1, 2, 3, 1, 4, 2, 5, 3, 1};

    // Simulate memory accesses with logging
    for (int addr : accesses) {
        int outer = addr / 2;
        int inner = addr % 2;

        int frame = table.lookup(outer, inner);
        if (frame == -1) {
            // Page fault occurs
            logger.log("PAGE_FAULT", "(" + std::to_string(outer) + "," + std::to_string(inner) + ")");
            frame = addr;
            table.insert(outer, inner, frame);
            tlb.insert(addr, frame);
            std::cout << "Inserted page " << addr << " into frame " << frame << std::endl;
        } else {
            // Page found in memory
            logger.log("TLB_HIT", "Page " + std::to_string(addr));
            std::cout << "TLB hit for page " << addr << std::endl;
        }

        // Simulate TLB lookup
        int res = tlb.lookup(addr);
        if (res == -1) {
            logger.log("TLB_MISS", "Page " + std::to_string(addr));
            std::cout << "TLB miss for page " << addr << std::endl;
        }

        // Simulate Clock replacement policy (alternate read/write)
        clock.accessPage(addr, addr % 2 == 0);

        // Delay for spacing timestamps in log
        std::this_thread::sleep_for(std::chrono::milliseconds(250));
    }

    // Close log
    logger.close();

    std::cout << "\nSimulation complete. Log saved to vm_log.csv\n";
    std::cout << "Run 'python3 plot.py' to generate timeline graph.\n";
    return 0;
}
