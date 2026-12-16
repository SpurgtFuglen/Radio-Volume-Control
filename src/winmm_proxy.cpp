// ---------------------------------------------------------------------------
// winmm_proxy.cpp
//
// Builds the mod as a drop-in replacement for winmm.dll. Placed in the game's
// bin\ folder it is loaded automatically at startup, because larp.exe imports
// winmm.dll and Windows searches the executable's own directory first.
//
// Every export is forwarded to the real winmm.dll in System32, so nothing the
// game asks of it behaves differently. The mod itself starts from DllMain in
// dllmain.cpp, exactly as it did when injected.
// ---------------------------------------------------------------------------

#include "winmm_forwards.h"
