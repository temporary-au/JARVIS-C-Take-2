#ifndef JARVIS_NATIVE_H
#define JARVIS_NATIVE_H

#include <stddef.h>
#include <wchar.h>

#ifdef _WIN32
  #define JARVIS_API __declspec(dllexport)
#else
  #define JARVIS_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Returns 0 on success, -1 for an unknown mode, -2 for a small output buffer. */
JARVIS_API int jarvis_model_filename(const char *mode, char *output, size_t capacity);

/* Returns the number of desktop modes. */
JARVIS_API int jarvis_model_mode_count(void);

/* Checks already-canonical absolute paths. Returns 1 when candidate is root
   or a descendant, 0 when outside, and -1 for invalid arguments. */
JARVIS_API int jarvis_path_is_within(const wchar_t *root, const wchar_t *candidate);

#ifdef __cplusplus
}
#endif
#endif
