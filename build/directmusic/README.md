# build/directmusic/ -- Microsoft's DirectMusic for the music of the game

The game plays its music with DirectMusic. It does not work with the
DirectMusic of Wine:

- With Wine 9.0, the game gives "Direct Music Error: E_FAIL", and there is no
  music.
- The game can also stop with an access violation in `MusicPlayer::LoadMotifs`
  (`docs/RETAIL_BUGS.md`). This occurred on one computer. We did not cause it
  again with Wine 9.0. The retail game has the same code.

Thus each game directory that `build/all.sh` makes has the DirectMusic of
Microsoft (`build/gamedir.py`):

- **The DLLs.** The nine files of `ext/toolchains/directmusic-5.3.1.904/`, with
  the names `ms_<name>.dll`. Wine always loads its own DLL for a name such as
  `dmime.dll`. It has none with the name `ms_dmime.dll`, thus it loads the file.
- **The manifest.** `client.exe.manifest` gives the DLL for each COM class
  (registration-free COM). `client.exe` has no manifest of its own, thus Wine
  and Windows read this file. It is not necessary to change the code, the
  registry or the Wine prefix.

The method and the list of the classes come from nolfsrc.

To play without music, start the game with `+c_DisableMusic 1`.
