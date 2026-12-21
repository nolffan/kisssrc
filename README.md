# kisssrc

*KISS Psycho Circus: The Nightmare Child* (Third Law Interactive, 2000),
rebuilt from source, for preservation. The game runs on LithTech 1.5,
Monolith's engine of *Shogo* and *Blood II*, developed further.

Third Law never released any source of the game, and Monolith never
released the source of this engine. Thus all of it is a reconstruction
from the retail binaries. As for the other LithTech projects
([nolfsrc](https://github.com/nolffan/nolfsrc),
[avp2src](https://github.com/nolffan/avp2src) and others), the aim is two
builds:

- **legacy**: the retail game, rebuilt so that it compiles back to the
  retail binaries byte for byte, as far as that can be done -- with the
  compilers Third Law used, Visual C++ 6.0 in the revisions that each
  binary's Rich header names, under Wine;
- **modern**: the same source with fixes and new features
  (`KISSSRC_MODERN`, `docs/MODERN.md`), to make the game playable on modern
  machines.

The retail game is *KISS Psycho Circus: The Nightmare Child* (Europe) with
Third Law's English patches 1.12 and 1.13 over it. This repository holds
no part of it: `make retail` installs it from your own image of the disc
and the two patch programs (`docs/BUILDING.md`).

```sh
git submodule update --init
ln <your disc image> <the two patches> isos/   # isos/SHA256SUMS
make retail                     # install the retail game into out/retail/
make progress                   # score our build against the retail binaries
make help                       # everything else
```

## Where it stands

Started. `make retail` installs the retail game from the disc image and
the patches, the compilers are in `ext/toolchains/` (`msvc-6.00-8168`,
`-8447`, `-8799`), and the scoreboard scores every retail binary against
our build. There is no source yet. `docs/PLAN.md` is the plan, package by
package.

## Progress

How much of each binary compiles to exactly the bytes of the retail game,
function by function: the table, and how the scoring works and what it
leaves out, are in [`progress/README.md`](progress/README.md). Which
compiler built each binary, and the evidence, is `progress/COMPILERS.md`.

The bugs of the retail game, as they are found, are in
[`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md); what the modern build
changes is in [`docs/MODERN.md`](docs/MODERN.md).
