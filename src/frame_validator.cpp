#include "radio/frame_validator.hpp"

namespace radio {

FrameValidator::FrameValidator(std::size_t max_payload_bytes)
    : max_payload_bytes_(max_payload_bytes) {}

ValidationCode FrameValidator::validate(const RadioFrame& frame,
                                        std::uint64_t last_sequence) const {
    if (frame.payload.empty()) {
        return ValidationCode::EmptyPayload;
    }
    if (frame.payload.size() > max_payload_bytes_) {
        return ValidationCode::PayloadTooLarge;
    }
    if (frame.sequence <= last_sequence) {
        return ValidationCode::SequenceOutOfOrder;
    }
    if (frame.signal_dbm < -120 || frame.signal_dbm > 0) {
        return ValidationCode::SignalOutOfRange;
    }
    return ValidationCode::Accepted;
}

const char* to_string(ValidationCode code) {
    switch (code) {
        case ValidationCode::Accepted: return "accepted";
        case ValidationCode::EmptyPayload: return "empty_payload";
        case ValidationCode::PayloadTooLarge: return "payload_too_large";
        case ValidationCode::SequenceOutOfOrder: return "sequence_out_of_order";
        case ValidationCode::SignalOutOfRange: return "signal_out_of_range";
    }
    return "unknown";
}

}  // namespace radio
