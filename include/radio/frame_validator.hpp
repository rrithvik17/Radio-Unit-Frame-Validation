#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

namespace radio {

struct RadioFrame {
    std::uint64_t sequence{};
    int signal_dbm{};
    std::string payload;
};

enum class ValidationCode {
    Accepted,
    EmptyPayload,
    PayloadTooLarge,
    SequenceOutOfOrder,
    SignalOutOfRange
};

class FrameValidator {
public:
    explicit FrameValidator(std::size_t max_payload_bytes = 4096);
    ValidationCode validate(const RadioFrame& frame, std::uint64_t last_sequence) const;

private:
    std::size_t max_payload_bytes_;
};

const char* to_string(ValidationCode code);

}  // namespace radio
