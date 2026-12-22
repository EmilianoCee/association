// Starting point for the real board: copy this folder to ports/<mcu>/ and
// fill in the TODOs with the vendor SDK. The stubs report failure, so an
// unfinished port halts at startup rather than pretending to work.
#include "app/player.h"
#include "app/tone_decoder.h"
#include "config/board.h"
#include "hal/hal.h"

namespace {

class I2sOut final : public hal::AudioOut {
public:
    bool configure(uint32_t) override { return false; }              // TODO: I2S clock + DMA
    size_t write(const int16_t*, size_t) override { return 0; }      // TODO: fill DMA buffer
    void setPaused(bool) override {}                                 // TODO
    void flush() override {}                                         // TODO
};

class SdStorage final : public hal::Storage {
public:
    bool mount() override { return false; }                          // TODO: SD init + FatFs
    size_t trackCount() override { return 0; }                       // TODO
    bool open(size_t) override { return false; }                     // TODO
    size_t read(void*, size_t) override { return 0; }                // TODO
    void close() override {}                                         // TODO
};

class GpioButtons final : public hal::Buttons {
public:
    hal::Button poll() override { return hal::Button::None; }        // TODO: read + debounce
};

I2sOut audioOut;
SdStorage storage;
GpioButtons buttons;
app::ToneDecoder decoder;
app::Player player(storage, audioOut, buttons, decoder);

[[noreturn]] void fault() {
    for (;;) {
        // TODO: blink an error LED
    }
}

}  // namespace

int main() {
    // TODO: clocks, GPIO, power rails
    if (!player.begin()) fault();
    for (;;) player.poll();
}
