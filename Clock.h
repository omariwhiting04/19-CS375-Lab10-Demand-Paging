#ifndef CLOCK_H
#define CLOCK_H

#include <iostream>
#include <vector>

struct Frame {
    int page;
    bool ref;
    bool modified;
};

class Clock {
    std::vector<Frame> frames;
    int pointer;

public:
    Clock(int size) : pointer(0) {
        frames.resize(size, {-1, false, false});
    }

    void accessPage(int page, bool write) {
        for (auto& f : frames) {
            if (f.page == page) {
                f.ref = true;
                if (write) f.modified = true;
                return;
            }
        }
        replacePage(page, write);
    }

    void replacePage(int page, bool write) {
        while (true) {
            Frame& f = frames[pointer];
            if (!f.ref) {
                std::cout << "Replacing page " << f.page << " with " << page << std::endl;
                f.page = page;
                f.ref = true;
                f.modified = write;
                pointer = (pointer + 1) % frames.size();
                break;
            }
            f.ref = false;
            pointer = (pointer + 1) % frames.size();
        }
    }
};

#endif
