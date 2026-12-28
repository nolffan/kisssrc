# Assets

Files of the retail game that the repository keeps, because a build without
the retail game (`NODISCS=1`, the CI) needs them.
[`docs/LICENSE_NOTES.md`](../docs/LICENSE_NOTES.md) tells whose they are.

| Directory | What |
|---|---|
| `art/launcher/` | the pictures, the icon and the sounds that are compiled into the launcher |
| `art/client/` | the icon and the console font that are compiled into `client.exe` |
| `update/` | the data files that Third Law's patches 1.12 and 1.13 install. The public archives have them, thus the player needs no patch |

`update/` has no program: the archives have our own. `build/assets.py`
manages this directory:

- `build/assets.py list` shows the files;
- `build/assets.py write` copies them again from the retail game
  (`make retail`);
- `build/assets.py check` compares them with the retail game. Each build with
  the retail game does this.

Git must not change these files: `.gitattributes` marks them as binary.
