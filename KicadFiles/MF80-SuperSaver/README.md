# [MF80-SuperSaver](../../README.md)

## [Layout](../../layouts/MF80-SuperSaver/README.md)

[![MF80-SuperSaver layout options](https://cdn.jsdelivr.net/gh/my-fi-25073/MF80@1d258c46049a2892b4121f587d73f1e30c675124/layouts/MF80-SuperSaver/multi-layout.png)](../../layouts/MF80-SuperSaver/multi-layout.json)

## Snap off the navigation block

Skip this to keep the 18.25U board. Removing the block leaves a 15U board that connects USB through its own JST connector (J1) or the Pico-EZmate connector (J5).

1. Unplug USB and cut all three jumpers on the back: **VBUS**, **D-** and **D+**.
2. If the JST connector on the navigation block (J3) is soldered, remove it first. It sits across the break line.
3. Support the main board along the row of small holes and bend the block until each tab snaps.
4. File the edges smooth and make sure no copper from the two sides touches.
5. In VIA, set **Navigation block** to **Detached**.

## Render

![MF80-SuperSaver PCB, front, back and angled views](https://cdn.jsdelivr.net/gh/my-fi-25073/MF80@1d258c46049a2892b4121f587d73f1e30c675124/images/MF80-SuperSaver-render.png)
