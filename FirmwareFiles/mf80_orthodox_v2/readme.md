# MF80-Orthodox v2 firmware

[VIA · MF80 Orthodox v2](via.json) · [Default keymap](keymaps/default/keymap.c) · [VIA keymap](keymaps/via/keymap.c)

For the current MF80-Orthodox PCB, which uses a new pin assignment. The previous PCB uses `../frogox_tr/`. The pins differ, so the two firmwares are not interchangeable. Both revisions share the same key addresses and USB ID.

STM32F072 · STM32 DFU · COL2ROW · PMW3360 · USB `0x4D46:0x4647`

## Pins

| Function | GPIO |
|---|---|
| ROW0–5 | PA10, PA3, PA2, PA1, PA0, PF1 |
| COL0–16 | PA9, PA8, PB15, PB14, PB13, PB12, PB11, PB10, PB2, PB1, PB0, PA7, PA6, PA5, PF0, PB8, PA15 |
| Num · Scroll · Caps Lock LED | PA4, PB7, PB9 |
| PMW3360 | CS PB6, SCK PB3, MISO PB4, MOSI PB5 |

PA13, PA14 (SWD) and PC13–PC15 are unused.

## Keymaps

- `default`: one layer with mouse buttons
- `via`: the same six layers as the previous revision's `myfi` keymap, with VIA enabled

Hold `DRG_SCR` and roll the trackball to scroll. The default sensitivity is 900 CPI.

## QMK

`qmk_userspace/keyboards/myfi/mf80_orthodox_v2/`

```sh
qmk compile -kb myfi/mf80_orthodox_v2 -km default
qmk compile -kb myfi/mf80_orthodox_v2 -km via
```

Flash the `via` build, then load [via.json](via.json) in VIA.
