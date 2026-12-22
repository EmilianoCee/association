// Desktop port: runs the player against a fake two-track library and writes
// what the DAC would have received to a WAV file.
#include <cstdio>

#include "app/player.h"
#include "app/tone_decoder.h"

namespace {

class WavOut final : public hal::AudioOut {
public:
    bool openFile(const char* path) {
        file_ = std::fopen(path, "wb");
        return file_ && writeHeader();
    }
    bool configure(uint32_t rate) override {
        // A WAV file has a single rate, so it cannot change between tracks.
        if (frames_ > 0 && rate != rate_) return false;
        rate_ = rate;
        return true;
    }
    size_t write(const int16_t* frames, size_t n) override {
        for (size_t i = 0; i < n * 2; ++i) put(static_cast<uint16_t>(frames[i]), 2);
        frames_ += static_cast<uint32_t>(n);
        return n;
    }
    void setPaused(bool) override {}
    void flush() override {}

    bool finish() {
        std::rewind(file_);
        const bool ok = writeHeader();
        return std::fclose(file_) == 0 && ok;
    }
    uint32_t frames() const { return frames_; }

private:
    void put(uint32_t v, int bytes) {
        for (int i = 0; i < bytes; ++i) std::fputc((v >> (8 * i)) & 0xff, file_);
    }
    bool writeHeader() {
        const uint32_t dataBytes = frames_ * 4;
        std::fputs("RIFF", file_);
        put(36 + dataBytes, 4);
        std::fputs("WAVEfmt ", file_);
        put(16, 4);
        put(1, 2);  // PCM
        put(2, 2);  // stereo
        put(rate_, 4);
        put(rate_ * 4, 4);
        put(4, 2);
        put(16, 2);
        std::fputs("data", file_);
        put(dataBytes, 4);
        return !std::ferror(file_);
    }
    std::FILE* file_ = nullptr;
    uint32_t rate_ = 44100;
    uint32_t frames_ = 0;
};

class FakeStorage final : public hal::Storage {
public:
    bool mount() override { return true; }
    size_t trackCount() override { return 2; }
    bool open(size_t) override { return true; }
    size_t read(void*, size_t) override { return 0; }
    void close() override {}
};

// Presses play once.
class ScriptedButtons final : public hal::Buttons {
public:
    hal::Button poll() override {
        if (pressed_) return hal::Button::None;
        pressed_ = true;
        return hal::Button::PlayPause;
    }

private:
    bool pressed_ = false;
};

}  // namespace

int main(int argc, char** argv) {
    const char* path = argc > 1 ? argv[1] : "out.wav";
    WavOut out;
    FakeStorage storage;
    ScriptedButtons buttons;
    app::ToneDecoder decoder;
    app::Player player(storage, out, buttons, decoder);

    if (!out.openFile(path) || !player.begin()) {
        std::fprintf(stderr, "startup failed\n");
        return 1;
    }
    do {
        player.poll();
    } while (player.state() != app::State::Stopped);

    if (!out.finish()) {
        std::fprintf(stderr, "could not write %s\n", path);
        return 1;
    }
    std::printf("wrote %u frames to %s\n", static_cast<unsigned>(out.frames()), path);
    return 0;
}
