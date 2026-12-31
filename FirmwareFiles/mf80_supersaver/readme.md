# MF80-SuperSaver firmware

[VIA](via.json) · [Default keymap](keymaps/default/keymap.c) · [VIA keymap](keymaps/via/keymap.c)

STM32F072 · STM32 DFU · COL2ROW · USB `0x4D46:0x8015`

## Pins

| Function | GPIO |
|---|---|
| ROW0–5 | PB10, PB1, PB0, PA5, PA4, PA3 |
| COL0–17 | PA7, PA10, PF1, PF0, PC15, PC14, PC13, PB9, PB8, PB7, PB6, PB5, PB4, PB3, PA15, PA9, PA8, PB15 |
| Num · Scroll · Caps Lock LED | PB2, PB11, PA6 |

The 6U, 7U and 15U bars share key address `5,7`.

COL15–17 serve the 13 navigation keys. After you snap the block off, set **Navigation block** to **Detached** in VIA.

## QMK

`qmk_userspace/keyboards/myfi/mf80_supersaver/`

```sh
qmk compile -kb myfi/mf80_supersaver -km default
qmk compile -kb myfi/mf80_supersaver -km via
```

Flash the `via` build, then load [via.json](via.json) in VIA.
