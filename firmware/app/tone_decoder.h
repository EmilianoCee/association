// PLACEHOLDER: ignores the file contents and produces a one-second 441 Hz
// square wave, to exercise the audio path before a real MP3 decoder exists.
#pragma once
#include "app/decoder.h"

namespace app {

class ToneDecoder final : public Decoder {
public:
    bool begin(hal::Storage&) override {
        position_ = 0;
        return true;
    }
    uint32_t sampleRateHz() const override { return kRate; }
    size_t decode(int16_t* frames, size_t maxFrames) override {
        size_t n = 0;
        for (; n < maxFrames && position_ < kRate; ++n, ++position_) {
            const int16_t s = (position_ % 100) < 50 ? 4000 : -4000;
            frames[2 * n] = s;
            frames[2 * n + 1] = s;
        }
        return n;
    }

private:
    static constexpr uint32_t kRate = 44100;
    uint32_t position_ = 0;
};

}  // namespace app
