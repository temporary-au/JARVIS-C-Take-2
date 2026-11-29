#include "jarvis_native.h"
#include <string.h>

typedef struct {
    const char *mode;
    const char *filename;
} jarvis_model_entry;

static const jarvis_model_entry MODEL_CATALOGUE[] = {
    { "Intelligent", "Intelligent.gguf" },
    { "Balanced",   "Balanced.gguf" },
    { "Speed",      "Speed.gguf" }
};

JARVIS_API int jarvis_model_filename(const char *mode, char *output, size_t capacity)
{
    size_t i;
    size_t required;
    if (mode == NULL || output == NULL || capacity == 0) return -1;

    for (i = 0; i < sizeof(MODEL_CATALOGUE) / sizeof(MODEL_CATALOGUE[0]); ++i) {
        if (strcmp(mode, MODEL_CATALOGUE[i].mode) == 0) {
            required = strlen(MODEL_CATALOGUE[i].filename) + 1;
            if (capacity < required) return -2;
            memcpy(output, MODEL_CATALOGUE[i].filename, required);
            return 0;
        }
    }
    output[0] = '\0';
    return -1;
}

JARVIS_API int jarvis_model_mode_count(void)
{
    return (int)(sizeof(MODEL_CATALOGUE) / sizeof(MODEL_CATALOGUE[0]));
}


JARVIS_API int jarvis_path_is_within(const wchar_t *root, const wchar_t *candidate)
{
    size_t root_length;
    int comparison;
    wchar_t boundary;

    if (root == NULL || candidate == NULL || root[0] == L'\0' || candidate[0] == L'\0')
        return -1;

    root_length = wcslen(root);
    while (root_length > 1 && (root[root_length - 1] == L'\\' || root[root_length - 1] == L'/'))
        --root_length;

#ifdef _WIN32
    comparison = _wcsnicmp(root, candidate, root_length);
#else
    comparison = wcsncmp(root, candidate, root_length);
#endif
    if (comparison != 0)
        return 0;

    if (candidate[root_length] == L'\0')
        return 1;

    boundary = candidate[root_length];
    if (boundary != L'\\' && boundary != L'/')
        return 0;

    return 1;
}
