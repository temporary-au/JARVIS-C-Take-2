JARVIS native core
==================
jarvis_native.c is the Windows-native C component used by the desktop Python UI.
It owns the authoritative desktop model-mode catalogue. The Python layer calls
this exported C API through ctypes; a validated Python catalogue remains as a
safe source-mode fallback when the DLL is not present.

The USB edition intentionally keeps its independent model catalogue and does
not load this desktop DLL.
