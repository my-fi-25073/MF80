# MF80-desreveR firmware

[VIA](via.json) · [Default keymap](keymaps/default/keymap.c) · [VIA keymap](keymaps/via/keymap.c)

STM32F072 · STM32 DFU · COL2ROW · USB `0x4D46:0x80DE`

## Pins

| Function | GPIO |
|---|---|
| ROW0–5 | PB11, PA15, PA5, PA7, PB2, PB10 |
| COL0–17 | PB1, PB0, PB8, PA4, PA3, PA2, PA1, PA0, PF1, PF0, PC15, PC14, PC13, PB7, PB6, PB5, PB4, PB3 |
| LED1 | PA9 |
| LED2 | PB12 |
| LED3 | PB9 |
| LED4 Caps Lock | PA6 |
| LED5 | PB15 |
| LED6 | PB13 |

The 4U bar and the left 2U bar share key address `5,8`.

## QMK

`qmk_userspace/keyboards/myfi/mf80_desrever/`

```sh
qmk compile -kb myfi/mf80_desrever -km default
qmk compile -kb myfi/mf80_desrever -km via
```

Flash the `via` build, then load [via.json](via.json) in VIA.
