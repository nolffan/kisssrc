# Code of the modern build only

[`docs/MODERN.md`](../../docs/MODERN.md) describes each item. The legacy build
compiles nothing here.

| Directory | What |
|---|---|
| `launcher/` | `psycho.exe` as a direct start, and `PsychoLauncher.exe` (M-1, M-3) |
| `cshell/` | headers for `cshell.dll`: the video menu, the controller, the default keys, the frame time, the scale of the menus and the HUD |
| `gamespy/` | the master server for `dedicated.exe` and the join menu (M-18) |
| `smackw32/` | the Smacker player on FFmpeg (M-13). `build/ext.sh` builds it |

The modern code of the engine is beside the retail code:
`src/engine/client/m*.h`, `src/engine/d3d/d3d_modern.*` and
`src/engine/d3d9/` (the Direct3D 9 layer, M-21).
