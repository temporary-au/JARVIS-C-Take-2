"""ctypes bridge to the native C core.

The Windows build ships native/JARVISNative.dll inside PyInstaller's _internal
runtime. Source checkouts remain usable without a compiler via the identical
validated fallback catalogue below.
"""
from __future__ import annotations

import ctypes
import sys
from pathlib import Path

_FALLBACK = {
    "Intelligent": "Intelligent.gguf",
    "Balanced": "Balanced.gguf",
    "Speed": "Speed.gguf",
}

def _load_library():
    candidates = []
    app_dir = Path(sys.executable).resolve().parent if getattr(sys, "frozen", False) else Path(__file__).resolve().parents[1]
    candidates.append(app_dir / "native" / "JARVISNative.dll")
    bundled = getattr(sys, "_MEIPASS", None)
    if bundled:
        candidates.append(Path(bundled) / "native" / "JARVISNative.dll")
    for candidate in candidates:
        if candidate.is_file():
            try:
                library = ctypes.WinDLL(str(candidate)) if sys.platform == "win32" else ctypes.CDLL(str(candidate))
                library.jarvis_model_filename.argtypes = [ctypes.c_char_p, ctypes.c_char_p, ctypes.c_size_t]
                library.jarvis_model_filename.restype = ctypes.c_int
                library.jarvis_model_mode_count.argtypes = []
                library.jarvis_model_mode_count.restype = ctypes.c_int
                library.jarvis_path_is_within.argtypes = [ctypes.c_wchar_p, ctypes.c_wchar_p]
                library.jarvis_path_is_within.restype = ctypes.c_int
                return library
            except (OSError, AttributeError):
                continue
    return None

_NATIVE = _load_library()
NATIVE_AVAILABLE = _NATIVE is not None

def model_filename(mode: str) -> str:
    """Resolve the exact model filename through C, with a source-mode fallback."""
    if mode not in _FALLBACK:
        raise ValueError(f"Unknown AI mode: {mode}")
    if _NATIVE is None:
        return _FALLBACK[mode]
    output = ctypes.create_string_buffer(128)
    status = _NATIVE.jarvis_model_filename(mode.encode("ascii"), output, len(output))
    if status != 0:
        raise RuntimeError(f"Native model catalogue failed for mode {mode!r} (status {status}).")
    value = output.value.decode("ascii")
    if value != _FALLBACK[mode]:
        raise RuntimeError("Native and Python model catalogues do not match.")
    return value

def native_mode_count() -> int | None:
    return _NATIVE.jarvis_model_mode_count() if _NATIVE is not None else None


def path_is_within(root: str, candidate: str) -> bool | None:
    """Native boundary check for canonical absolute filesystem paths.

    None means the native library is unavailable and the caller should use its
    Python fallback. The C routine does not resolve symlinks; pass Path.resolve()
    results so the check is performed against canonical paths.
    """
    if _NATIVE is None:
        return None
    status = _NATIVE.jarvis_path_is_within(str(root), str(candidate))
    if status < 0:
        raise ValueError("Native path boundary check received an invalid path.")
    return status == 1
