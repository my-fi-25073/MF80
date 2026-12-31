# [MF80-CUTLine](../../README.md)

## [Layout](../../layouts/MF80-CUTLine/README.md)

[![MF80-CUTLine layout options](https://cdn.jsdelivr.net/gh/my-fi-25073/MF80@f66414e0a24ed68d93d9e5d58889c1abd4893a94/layouts/MF80-CUTLine/multi-layout.png)](../../layouts/MF80-CUTLine/multi-layout.json)

CUTLine is named after its break line. The front artwork spells **CUTLINE**, and the line you snap forms the upright of the L: **CUT** stays on the main board, and the foot of the L and **INE** come off with the navigation block.

## Snap off the navigation block

Skip this to keep the 18U board. Removing the block leaves a 15U board that connects USB through its own JST connector (J1) or the Pico-EZmate connector (J5).

1. Unplug USB and cut all three jumpers on the back: **VBUS**, **D-** and **D+**.
2. If the JST connector on the navigation block (J3) is soldered, remove it first. It sits across the break line.
3. Find the slotted white strip between the two boards, the upright of the L. Support the main board along the row of small holes in the strip and bend the block until each tab snaps.
4. File the edges smooth and make sure no copper from the two sides touches.
5. In VIA, set **Navigation block** to **Detached**.

## Render

![MF80-CUTLine PCB, front, back and angled views](https://cdn.jsdelivr.net/gh/my-fi-25073/MF80@f66414e0a24ed68d93d9e5d58889c1abd4893a94/images/MF80-CUTLine-render.png)
