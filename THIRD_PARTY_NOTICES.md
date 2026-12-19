# Third-party notices

## PojavLauncher

Pojav Control references and adapts the custom-controls concepts and virtual-mouse interaction model from PojavLauncher.

- Project: https://github.com/TeamPojavLauncher/PojavLauncher
- Reference revision: v3_openjdk
- Relevant source areas: `customcontrols/`, especially `customcontrols/mouse/`, `ControlLayout.java`, and `CustomControlsActivity.java`.
- Reused vector resources in this project: `ic_pojav_virtual_mouse.xml` and `ic_pojav_custom_controls.xml`.
- License: GNU Lesser General Public License v3.0 (LGPL-3.0); see [LGPL-3.0.txt](LGPL-3.0.txt).

The standalone Pojav Control app is not the Pojav game input runtime. Android Accessibility gestures cannot reproduce Pojav's internal GLFW mouse injection or Android pointer-capture pipeline. The UI, JSON editor, and touchpad interaction are adapted where the Android API boundary permits; exact in-game mouse events require integration inside PojavLauncher or an equivalent input bridge.
