# tools

**`gen_winmm_forwards.py`** regenerates `src/winmm_forwards.h` from a
`dumpbin /exports` listing of the real `winmm.dll`. Only needed if you're
targeting a Windows version whose export set differs.

**`LoadMod.cpp`** is the original injector, kept for reference. It is no longer
used — the proxy DLL loads itself. Build it with:

```
cl /EHsc LoadMod.cpp
```

It needs administrator rights and the game already running, which is exactly
what the proxy approach removes.
