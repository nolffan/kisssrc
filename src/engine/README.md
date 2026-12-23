# The engine

The source of `client.exe`, `server.dll`, `d3d.ren`, `cdaudio.dll` and
`ima.dll`, and of the static libraries that they link (`lib/`,
`../lithshared/RedMgr/`).

It starts from shogosrc's reconstruction of LithTech 1.0, the engine of
*Shogo* 2.2. The import is from shogosrc `360d035ba696f1fc28a88db46621d5bb78278bfd`,
without its debug and modern code. It is an import of one time: changes in
shogosrc do not come here automatically.

*KISS Psycho Circus* uses LithTech 1.5. Thus a function here is the
function of KISS only when `make progress` gives it as identical
(`progress/identical.txt`). All other code is still Shogo's.

**Addresses in the comments.** Most of them are addresses in the binaries
of *Shogo* 2.2, not of KISS. A comment that gives a KISS address says
"KISS". When you make a function match, replace its address.

Not imported from shogosrc:

- `soft` (the software renderer), `softsnd` and `launch`: KISS does not
  have these binaries.

`DE_Msg/` is the source of `DE_Msg.dll`, the messages of the engine. It is
not in shogosrc: it comes from the retail file (`docs/PLAN.md`).
