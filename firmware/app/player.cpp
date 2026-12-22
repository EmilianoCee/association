#include "app/player.h"

namespace app {

bool Player::begin() {
    if (!storage_.mount()) return false;
    trackCount_ = storage_.trackCount();
    return trackCount_ > 0;
}

void Player::poll() {
    handle(buttons_.poll());
    if (state_ == State::Playing) pumpAudio();
}

void Player::handle(hal::Button b) {
    switch (b) {
        case hal::Button::None:
            break;
        case hal::Button::PlayPause:
            if (state_ == State::Stopped) {
                startTrack(track_);
            } else {
                const bool pause = state_ == State::Playing;
                out_.setPaused(pause);
                state_ = pause ? State::Paused : State::Playing;
            }
            break;
        case hal::Button::Next:
            skip(true);
            break;
        case hal::Button::Prev:
            skip(false);
            break;
        case hal::Button::VolumeUp:
            volume_ = volume_ + kVolumeStep > 100 ? 100 : volume_ + kVolumeStep;
            break;
        case hal::Button::VolumeDown:
            volume_ = volume_ < kVolumeStep ? 0 : volume_ - kVolumeStep;
            break;
    }
}

void Player::startTrack(size_t index) {
    if (index >= trackCount_) return;
    storage_.close();
    track_ = index;
    blockFrames_ = blockSent_ = 0;
    state_ = State::Playing;
    out_.setPaused(false);
    if (!storage_.open(index) || !decoder_.begin(storage_) ||
        !out_.configure(decoder_.sampleRateHz())) {
        stop();
    }
}

void Player::stop() {
    storage_.close();
    state_ = State::Stopped;
}

// User skip: wraps around the library and always starts playing.
void Player::skip(bool forward) {
    if (trackCount_ == 0) return;
    out_.flush();
    startTrack((track_ + (forward ? 1 : trackCount_ - 1)) % trackCount_);
}

// Natural end: advance, and stop after the last track.
void Player::trackEnded() {
    if (track_ + 1 < trackCount_) {
        startTrack(track_ + 1);
    } else {
        stop();
        track_ = 0;
    }
}

void Player::pumpAudio() {
    if (blockSent_ == blockFrames_) {
        blockSent_ = 0;
        blockFrames_ = decoder_.decode(block_, kBlockFrames);
        if (blockFrames_ == 0) {
            trackEnded();
            return;
        }
        for (size_t i = 0; i < blockFrames_ * 2; ++i) {
            block_[i] = static_cast<int16_t>(int32_t{block_[i]} * volume_ / 100);
        }
    }
    blockSent_ += out_.write(block_ + blockSent_ * 2, blockFrames_ - blockSent_);
}

}  // namespace app
