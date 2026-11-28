#pragma once

#include "radio/frame_validator.hpp"

#include <cstdint>

namespace radio {

struct RadioCounters {
    std::uint64_t accepted{};
    std::uint64_t rejected{};
};

class RadioUnit {
public:
    explicit RadioUnit(FrameValidator validator = FrameValidator{});
    ValidationCode ingest(const RadioFrame& frame);
    RadioCounters counters() const;
    std::uint64_t last_sequence() const;

private:
    FrameValidator validator_;
    std::uint64_t last_sequence_{};
    RadioCounters counters_{};
};

}  // namespace radio
