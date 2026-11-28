#include "radio/radio_unit.hpp"

#include <iostream>

int main() {
    radio::RadioUnit unit;
    const radio::RadioFrame frames[] = {
        {1, -65, "sync"},
        {2, -72, "payload"},
        {2, -72, "duplicate"},
    };

    for (const auto& frame : frames) {
        std::cout << "frame " << frame.sequence << ": "
                  << radio::to_string(unit.ingest(frame)) << '\n';
    }
    const auto counters = unit.counters();
    std::cout << "accepted=" << counters.accepted
              << " rejected=" << counters.rejected << '\n';
    return 0;
}
