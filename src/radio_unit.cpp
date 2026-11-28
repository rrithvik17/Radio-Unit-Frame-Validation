#include "radio/radio_unit.hpp"

namespace radio {

RadioUnit::RadioUnit(FrameValidator validator)
    : validator_(validator) {}

ValidationCode RadioUnit::ingest(const RadioFrame& frame) {
    const auto result = validator_.validate(frame, last_sequence_);
    if (result == ValidationCode::Accepted) {
        last_sequence_ = frame.sequence;
        ++counters_.accepted;
    } else {
        ++counters_.rejected;
    }
    return result;
}

RadioCounters RadioUnit::counters() const { return counters_; }

std::uint64_t RadioUnit::last_sequence() const { return last_sequence_; }

}  // namespace radio
