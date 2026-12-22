// Pin map for the custom PCB. Every pin is unassigned until the schematic
// is settled; ports should refuse to start while a pin they need is unset.
#pragma once

namespace board {

constexpr int kUnassigned = -1;

// I2S to DAC/codec
constexpr int kI2sBclk = kUnassigned;
constexpr int kI2sLrclk = kUnassigned;
constexpr int kI2sData = kUnassigned;

// microSD over SPI (SDMMC needs CLK/CMD/D0-D3 instead)
constexpr int kSdSck = kUnassigned;
constexpr int kSdMosi = kUnassigned;
constexpr int kSdMiso = kUnassigned;
constexpr int kSdCs = kUnassigned;

// Buttons
constexpr int kBtnPlayPause = kUnassigned;
constexpr int kBtnNext = kUnassigned;
constexpr int kBtnPrev = kUnassigned;
constexpr int kBtnVolumeUp = kUnassigned;
constexpr int kBtnVolumeDown = kUnassigned;

}  // namespace board
