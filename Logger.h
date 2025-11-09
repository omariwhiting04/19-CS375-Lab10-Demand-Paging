#ifndef LOGGER_H
#define LOGGER_H

#include <iostream>
#include <fstream>
#include <string>
#include <mutex>
#include <chrono>

class Logger {
    std::ofstream file;
    std::mutex logMutex;
    std::chrono::steady_clock::time_point start;

public:
    Logger(const std::string& filename = "vm_log.csv") {
        file.open(filename);
        start = std::chrono::steady_clock::now();
        file << "timestamp_ms,event,detail\n";
    }

    void log(const std::string& event, const std::string& detail) {
        std::lock_guard<std::mutex> lock(logMutex);
        auto now = std::chrono::steady_clock::now();
        long long ms =
            std::chrono::duration_cast<std::chrono::milliseconds>(now - start).count();
        file << ms << "," << event << "," << detail << "\n";
    }

    void close() {
        file.close();
    }
};

#endif
