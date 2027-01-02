[← MF80-CUTLine](../../KicadFiles/MF80-CUTLine/README.md)

# MF80-CUTLine Layout

STM32F072 · 6 × 18

The 15U bar replaces every key in the bottom row and uses the space bar's switch position. Choose **15U** under **Bottom row** in VIA.

The navigation block snaps off. Choose **Detached** under **Navigation block** in VIA after removing it.

Mount the space bar, ANSI Enter and both Shift stabilizers with the large holes towards the function row.

[Multi-Layout PNG](https://cdn.jsdelivr.net/gh/my-fi-25073/MF80@4ed2f83ade92ef3b7e4d0bfc226e7e3e525eeea8/layouts/MF80-CUTLine/multi-layout.png) · [KLE JSON](multi-layout.json)

| No. | Backspace | Enter | Caps | L Shift | R Shift | Space | Navigation | Keys | KLE |
| ---: | --- | --- | --- | --- | --- | --- | --- | ---: | --- |
| 1 | 2U | ANSI | Full | 2.25U | 2.75U | 7U | Detached | 74 | [JSON](001.json) |
| 2 | 1U + 1U | ISO | Stepped | 1.25U + 1U | 1.75U + 1U | 6U | Detached | 78 | [JSON](002.json) |
| 3 | 2U | ANSI | Full | 2.25U | 2.75U | 15U | Detached | 68 | [JSON](003.json) |
| 4 | 2U | ANSI | Full | 2.25U | 2.75U | 7U | Attached | 87 | [JSON](004.json) |
| 5 | 1U + 1U | ISO | Stepped | 1.25U + 1U | 1.75U + 1U | 6U | Attached | 91 | [JSON](005.json) |
| 6 | 2U | ANSI | Full | 2.25U | 2.75U | 15U | Attached | 81 | [JSON](006.json) |
