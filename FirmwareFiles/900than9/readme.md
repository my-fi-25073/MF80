# MF80-900Than9 firmware

[VIA · 900Than9](via.json) · [Default keymap](keymaps/default/keymap.c)

The default build includes VIA. Flash `myfi_900than9_default.bin`, then load `via.json` as a V3 definition in VIA. The keyboard uses USB VID `0x4D46` and PID `0x3930`.

VIA separates **Bottom Row** (Tsangan, WKL, HHKB or True HHKB) from **Spacebar Style**.

**Lighting → LED Indicator Options** lets each LED follow Caps Lock or Scroll Lock.

## Layout notes

- Standard and stepped Caps Lock share address `3,0` (MX56 and MX55). Both use the same VIA key.
- ANSI Enter (MX69), ISO Enter (MX51, rotated −90° on the PCB) and split Enter (MX70) share `3,14`. The key next to ISO Enter is MX68 at `3,13`. For BAE, check that the stem lines up with MX69 at the centre of the lower 2.25U section.
- MX95 at `5,4` is used by the five-key split and Korean 5U spacebar options. The historical Placer layout omits MX95 and labels MX69 as `3,13`. Use PCB references and VIA addresses when checking these keys.
- Check the actual stabilizer spacing against S98 before fitting a 10U bar. The centred 6U hole pair spans 95.25 mm and its midpoint is 0.025 mm left of MX98. The offset 6U option uses MX97.

## QMK

`qmk_firmware/keyboards/myfi/900than9/`

```sh
qmk compile -kb myfi/900than9 -km default
```
