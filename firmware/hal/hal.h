// Hardware abstraction layer. app/ only talks to the board through these
// interfaces; each folder in ports/ implements them for one platform.
#pragma once
#include <cstddef>
#include <cstdint>

namespace hal {

// Digital audio sink (I2S DAC/codec on the board, WAV file on the host).
class AudioOut {
public:
    virtual bool configure(uint32_t sampleRateHz) = 0;
    // Queue interleaved 16-bit stereo frames without blocking.
    // Returns the number of frames accepted (0 when the DMA buffer is full).
    virtual size_t write(const int16_t* frames, size_t frameCount) = 0;
    // Mute or stop the output while keeping queued frames.
    virtual void setPaused(bool paused) = 0;
    // Drop queued frames, e.g. when skipping tracks.
    virtual void flush() = 0;

protected:
    ~AudioOut() = default;
};

// Track storage (typically a microSD card with FAT). One file open at a time.
class Storage {
public:
    virtual bool mount() = 0;
    virtual size_t trackCount() = 0;
    virtual bool open(size_t trackIndex) = 0;
    // Returns bytes read; 0 means end of file or error.
    virtual size_t read(void* dst, size_t bytes) = 0;
    virtual void close() = 0;

protected:
    ~Storage() = default;
};

enum class Button : uint8_t { None, PlayPause, Next, Prev, VolumeUp, VolumeDown };

class Buttons {
public:
    // Returns one debounced press per call, or Button::None.
    virtual Button poll() = 0;

protected:
    ~Buttons() = default;
};

}  // namespace hal
