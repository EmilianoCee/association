#pragma once
#include <cstddef>
#include <cstdint>

#include "hal/hal.h"

namespace app {

// Turns the file currently open in Storage into 16-bit stereo PCM.
class Decoder {
public:
    // Parse the stream header. Returns false if the format is unsupported.
    virtual bool begin(hal::Storage& file) = 0;
    virtual uint32_t sampleRateHz() const = 0;
    // Returns frames produced; 0 means end of track.
    virtual size_t decode(int16_t* frames, size_t maxFrames) = 0;

protected:
    ~Decoder() = default;
};

}  // namespace app
