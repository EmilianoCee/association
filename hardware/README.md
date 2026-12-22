# Hardware

Schematic, layout and fabrication files for the custom PCB go here.

Blocks to settle, each with a counterpart in the firmware:

| Block | Firmware counterpart |
| --- | --- |
| MCU | `firmware/ports/<mcu>/` |
| DAC or codec, headphone amp | `hal::AudioOut` |
| microSD socket | `hal::Storage` |
| Buttons | `hal::Buttons` |
| Battery, charger, regulators | power setup in the port's `main()` |

Record pin assignments in `firmware/config/board.h`.
