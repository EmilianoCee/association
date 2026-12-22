#pragma once
#include <cstddef>
#include <cstdint>

#include "app/decoder.h"
#include "hal/hal.h"

namespace app {

enum class State : uint8_t { Stopped, Playing, Paused };

// Playback state machine. No heap, no blocking: call poll() from the main
// loop (or an RTOS task) often enough to keep the audio buffer full.
class Player {
public:
    Player(hal::Storage& storage, hal::AudioOut& out, hal::Buttons& buttons,
           Decoder& decoder)
        : storage_(storage), out_(out), buttons_(buttons), decoder_(decoder) {}

    bool begin();  // Mount storage. False if it fails or holds no tracks.
    void poll();

    State state() const { return state_; }
    size_t track() const { return track_; }
    uint8_t volume() const { return volume_; }  // 0-100

private:
    static constexpr size_t kBlockFrames = 256;
    static constexpr uint8_t kVolumeStep = 5;

    void handle(hal::Button b);
    void startTrack(size_t index);
    void stop();
    void skip(bool forward);
    void trackEnded();
    void pumpAudio();

    hal::Storage& storage_;
    hal::AudioOut& out_;
    hal::Buttons& buttons_;
    Decoder& decoder_;

    State state_ = State::Stopped;
    size_t trackCount_ = 0;
    size_t track_ = 0;
    uint8_t volume_ = 50;

    int16_t block_[kBlockFrames * 2] = {};
    size_t blockFrames_ = 0;  // valid frames in block_
    size_t blockSent_ = 0;    // frames already accepted by out_
};

}  // namespace app
