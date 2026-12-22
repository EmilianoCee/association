#include <cstdio>

#include "app/player.h"

#define CHECK(cond)                                                   \
    do {                                                              \
        if (!(cond)) {                                                \
            std::printf("%s:%d: failed: %s\n", __FILE__, __LINE__, #cond); \
            ++failures;                                               \
        }                                                             \
    } while (0)

static int failures = 0;

struct Storage final : hal::Storage {
    size_t tracks = 3;
    bool mount() override { return true; }
    size_t trackCount() override { return tracks; }
    bool open(size_t) override { return true; }
    size_t read(void*, size_t) override { return 0; }
    void close() override {}
};

// Accepts at most 100 frames per call, like a nearly full DMA buffer.
struct Out final : hal::AudioOut {
    size_t frames = 0;
    int16_t last = 0;
    bool configure(uint32_t) override { return true; }
    size_t write(const int16_t* f, size_t n) override {
        if (n > 100) n = 100;
        frames += n;
        last = f[0];
        return n;
    }
    void setPaused(bool) override {}
    void flush() override {}
};

struct Buttons final : hal::Buttons {
    hal::Button next = hal::Button::None;
    hal::Button poll() override {
        const auto b = next;
        next = hal::Button::None;
        return b;
    }
};

// 300 frames of constant 1000 per track.
struct Decoder final : app::Decoder {
    size_t left = 0;
    bool supported = true;
    bool begin(hal::Storage&) override {
        left = 300;
        return supported;
    }
    uint32_t sampleRateHz() const override { return 44100; }
    size_t decode(int16_t* f, size_t max) override {
        const size_t n = left < max ? left : max;
        for (size_t i = 0; i < n * 2; ++i) f[i] = 1000;
        left -= n;
        return n;
    }
};

struct Rig {
    Storage storage;
    Out out;
    Buttons buttons;
    Decoder decoder;
    app::Player player{storage, out, buttons, decoder};
    void press(hal::Button b) {
        buttons.next = b;
        player.poll();
    }
};

int main() {
    using hal::Button;
    using app::State;
    {   // Plays every track in full despite partial writes, then stops.
        Rig r;
        CHECK(r.player.begin());
        r.press(Button::PlayPause);
        for (int i = 0; i < 1000 && r.player.state() == State::Playing; ++i) r.player.poll();
        CHECK(r.player.state() == State::Stopped);
        CHECK(r.out.frames == 900);
        CHECK(r.out.last == 500);  // default volume is 50%
    }
    {   // Pause stops output; play resumes the same track.
        Rig r;
        r.player.begin();
        r.press(Button::PlayPause);
        r.press(Button::PlayPause);
        const size_t before = r.out.frames;
        r.player.poll();
        CHECK(r.player.state() == State::Paused);
        CHECK(r.out.frames == before);
        r.press(Button::PlayPause);
        CHECK(r.player.state() == State::Playing);
        CHECK(r.out.frames > before);
    }
    {   // Skipping wraps in both directions.
        Rig r;
        r.player.begin();
        r.press(Button::Prev);
        CHECK(r.player.track() == 2);
        r.press(Button::Next);
        CHECK(r.player.track() == 0);
    }
    {   // Volume clamps at both ends.
        Rig r;
        r.player.begin();
        for (int i = 0; i < 30; ++i) r.press(Button::VolumeUp);
        CHECK(r.player.volume() == 100);
        for (int i = 0; i < 30; ++i) r.press(Button::VolumeDown);
        CHECK(r.player.volume() == 0);
    }
    {   // Empty library and unsupported files do not play.
        Rig r;
        r.storage.tracks = 0;
        CHECK(!r.player.begin());
        r.press(Button::Next);
        CHECK(r.player.state() == State::Stopped);
        Rig u;
        u.decoder.supported = false;
        u.player.begin();
        u.press(Button::PlayPause);
        CHECK(u.player.state() == State::Stopped);
    }
    if (failures == 0) std::printf("all player tests passed\n");
    return failures != 0;
}
