#include "radio/radio_unit.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

int main() {
    radio::RadioUnit unit;
    int failures = 0;
    const auto expect = [&failures](bool condition, const char* description) {
        if (!condition) {
            ++failures;
            std::cerr << "FAILED: " << description << '\n';
        }
    };

    expect(unit.ingest({1, -70, "first"}) == radio::ValidationCode::Accepted,
           "accepts first valid frame");
    expect(unit.ingest({1, -70, "duplicate"}) == radio::ValidationCode::SequenceOutOfOrder,
           "rejects duplicate sequence");
    expect(unit.ingest({2, -70, ""}) == radio::ValidationCode::EmptyPayload,
           "rejects empty payload");
    expect(unit.ingest({2, -70, "second"}) == radio::ValidationCode::Accepted,
           "accepts next increasing sequence after rejection");
    expect(unit.ingest({3, 1, "bad signal"}) == radio::ValidationCode::SignalOutOfRange,
           "rejects signal above permitted range");

    const auto counters = unit.counters();
    expect(counters.accepted == 2, "counts accepted frames");
    expect(counters.rejected == 3, "counts rejected frames");
    expect(unit.last_sequence() == 2, "only advances sequence for accepted frames");
    expect(std::string(radio::to_string(radio::ValidationCode::PayloadTooLarge)) ==
               "payload_too_large",
           "provides stable validation code text");

    if (failures == 0) {
        std::cout << "All radio-unit tests passed\n";
    }
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
