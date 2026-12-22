# association
music player of sorts

## Layout

- `main/`: desktop prototypes (shape generator, symbol association engine)
- `firmware/`: MP3 player firmware
  - `app/`: portable playback logic
  - `hal/`: interfaces to the hardware
  - `config/board.h`: PCB pin map
  - `ports/host/`: desktop build, writes audio to a WAV file
  - `ports/template/`: starting point for the real MCU
- `hardware/`: PCB design files
- `audios/`: local music library, not tracked by git

## Build and run on a computer

```bash
cmake -S firmware -B build && cmake --build build
ctest --test-dir build --output-on-failure
./build/player out.wav
```

There is no MP3 decoder yet: `app/tone_decoder.h` plays a test tone. A real one
implements `app::Decoder`.
