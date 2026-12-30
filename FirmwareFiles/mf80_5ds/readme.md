# MF80-5Ds

STM32F072CBT6 · HSI48 with USB SOF sync · STM32 DFU · USB 4D46:805D

Both the default and VIA builds assume that all 8 front and 30 rear RGB LEDs are fitted. For the VIA build, turn off the V2 option in VIA's Design tab and load `via.json` from this folder. In Layouts, choose the options that match the fitted switches. The initial choices are 7U, ANSI, full Caps Lock, and unsplit Backspace and Shifts. A keymap already saved in VIA may differ from the initial keymap.

## Keys

In every layout, the key immediately left of Right Ctrl is Fn. With a split Right Shift, the outermost 1U key is also Fn. A split Left Shift gives Shift and NUBS; a split Backspace gives Backslash and Backspace. The key left of ISO Enter is NUHS. The characters produced depend on the host's keyboard language setting.

| Keys held | Function |
| --- | --- |
| Fn | L1. F1–F6 are mute, volume down, volume up, previous track, play/pause and next track. PrtSc is Num Lock; the arrow keys are Home, PgDn, End and PgUp. |
| Fn + number 2 | L2. F1 turns RGB on or off, F2/F3 select the next/previous effect, and F4–F11 decrease/increase hue, saturation, brightness and speed, one pair each. |
| Fn + number 3 | L3. U I O / J K L / N M , are keypad 789 / 456 / 123. Space is 0, Period is the decimal point and Enter is keypad Enter. |
| Fn + number 4 | L4. WASD moves the cursor, Q/E are Home/End and R/F are PgUp/PgDn. |

## Indicators and bypass settings

Front ULED1–5 show the highest active layer, one of L0–4. ULED20–22 show Caps, Num and Scroll. Turning RGB off also turns off the front RGB LEDs. DIP LEDs work independently. PrtSc and Pause share the L0 and L1 outputs, and Caps and Scroll are shared with their switch LEDs. Following the convention of the DASi320 in the same MF80 family, Esc is lit while L1 is active. It also stays lit during L2–4 combinations while Fn is held.

As shipped, the eight front positions have RGB LEDs (C2922787) fitted by the assembler and all solder jumpers are open. **Never bridge the jumper of a position that has an RGB LED fitted.**

To replace a failed RGB LED with a DIP LED:

1. Disconnect power and remove the failed RGB LED.
2. Find the jumper for that ULED in the table below and bridge only that jumper's two pads with solder.
3. Solder the DIP LED's cathode (K) to pad 5 and its anode (A) to pad 6. Leave the 220 Ω resistor on the DIP branch in place.
4. Set the matching bit of `MF80_DIP_MASK` in `config.h` and rebuild the firmware. Automatic detection is not supported.

To refit an RGB LED, first disconnect power, then remove the DIP LED and the solder bridge on its jumper. Clear the matching bit of `MF80_DIP_MASK`, rebuild the firmware and fit the RGB LED.

| ULED | 1 | 2 | 3 | 4 | 5 | 20 | 21 | 22 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| GPIO | PB9 | PB8 | PB7 | PB6 | PB5 | PB13 | PA8 | PB15 |
| Solder jumper | JP1 | JP2 | JP3 | JP4 | JP5 | JP20 | JP21 | JP22 |
| Bit value | 0x01 | 0x02 | 0x04 | 0x08 | 0x10 | 0x20 | 0x40 | 0x80 |

Add the bit values of the DIP positions. Use `0x00` for all RGB, `0xA0` when only Caps and Scroll are DIP, and `0xFF` when every front position is DIP. Data goes through PB4 → U5 → R8, then ULED1–10, 12–26 and 28–40 in that order, skipping only the bypassed positions. All coordinates are as seen from the front.

## Build and checks

Compare the source `FirmwareFiles/mf80_5ds` with `qmk_userspace/keyboards/myfi/mf80_5ds`, then copy only the changes from the source to the build folder. Keep personal keymaps. Built with QMK 6729379041, ARM GCC 15.2.0, ARM binutils and dfu-suffix.

```sh
qmk compile -kb myfi/mf80_5ds -km default
qmk compile -kb myfi/mf80_5ds -km via
```

To enter DFU, hold SW2 Boot, press and release SW1 Reset, then release Boot. PA14 is COL17, so it cannot also serve as the SWD clock during normal operation. PF0/1 and PC14/15 are columns and PC13 is ROW5, and HSE and LSE are off.

PB4 uses TIM3 CH1 AF1 and DMA1 channel 3. Timing follows page 7 of the OPSCO datasheets attached at JLCPCB for the [rear SK6805MICRO-J-000 B/1](https://jlcpcb.com/partdetail/OPSCOOptoelectronics-SK6805MICROJ/C2909056) and the [front SK6812MINI-HS-012 B/0](https://jlcpcb.com/partdetail/OpscoOptoelectronics-SK6812MINIHS/C2922787). QMK PWM runs at 24 MHz with a 30-tick period. A 0 is 8 ticks HIGH and 22 ticks LOW (about 333/917 ns), a 1 is 18 ticks HIGH and 12 ticks LOW (750/500 ns), and reset is 300 μs.

The USB current request is 500 mA. Initial brightness is 32, and the brightness keys change it in steps of 4. If EEPROM already holds a value, the saved brightness is used. VIA's 0–255 slider is scaled to the firmware range, and the final channel values of effects and indicators are limited to 64/255.

Page 6 of the two datasheets gives a per-channel current of 12 mA (14.5 max) for the front and 5 mA (6.3 max) for the rear. With all 38 RGB LEDs at full white, the typical total before limiting is 738 mA and the sum of the maximums is 915 mA. Assuming current is proportional to PWM duty, LED current at the brightness limit is about 185 mA, or about 230 mA using the maximums. These are not measurements, and the MCU, DIP LEDs, LED standby current and other loads are extra.

The LEDs are turned off before USB configuration and during suspend, and their state is refreshed on wake-up. LED power itself is not cut. Current and suspend compliance, waveforms, colours and lighting, every key input, DFU and USB detection, and reconnection after saving in VIA must be checked on real hardware.
