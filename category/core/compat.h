#pragma once

#include <stddef.h>
#include <string.h>

#ifdef __cplusplus
    #include <bit>
#else
    #if __has_include(<stdbit.h>)
        #include <stdbit.h>
    #endif
#endif

#ifdef __cplusplus
extern "C"
{
#endif

#ifdef __cplusplus
[[gnu::always_inline]] static inline bool monad_has_single_bit(size_t value)
{
    return std::has_single_bit(value);
}
#else
[[gnu::always_inline]] static inline int monad_has_single_bit(size_t value)
{
    #if __has_include(<stdbit.h>)
    return stdc_has_single_bit(value);
    #else
    return value != 0 && (value & (value - 1)) == 0;
    #endif
}
#endif

static inline size_t monad_strlcpy(
    char *dst, char const *src, size_t dst_size)
{
    size_t const src_len = strlen(src);

    if (dst_size != 0) {
        size_t const copy_len =
            src_len < (dst_size - 1) ? src_len : (dst_size - 1);
        memcpy(dst, src, copy_len);
        dst[copy_len] = '\0';
    }

    return src_len;
}

#ifdef __cplusplus
} // extern "C"
#endif