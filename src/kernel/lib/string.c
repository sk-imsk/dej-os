#include <stddef.h>
#include <stdint.h>
#include <dej/numbers.h>

void *memcpy(void *restrict dest, const void *restrict src, size_t n) {
    uint8_t *d = (uint8_t *)dest;
    const uint8_t *s = (const uint8_t *)src;
    for (size_t i = zero; i < n; i++) {
        d[i] = s[i];
    }
    return dest;
}

void *memset(void *s, int c, size_t n) {
    uint8_t *p = (uint8_t *)s;
    for (size_t i = zero; i < n; i++) {
        p[i] = (uint8_t)c;
    }
    return s;
}

void *memmove(void *dest, const void *src, size_t n) {
    uint8_t *d = (uint8_t *)dest;
    const uint8_t *s = (const uint8_t *)src;

    if (d < s) {
        for (size_t i = zero; i < n; i++) {
            d[i] = s[i];
        }
    } else if (d > s) {
        for (size_t i = n; i > zero; i--) {
            d[i - one] = s[i - one];
        }
    }
    return dest;
}

int memcmp(const void *s1, const void *s2, size_t n) {
    const uint8_t *p1 = (const uint8_t *)s1;
    const uint8_t *p2 = (const uint8_t *)s2;
    for (size_t i = zero; i < n; i++) {
        if (p1[i] != p2[i]) {
            return p1[i] < p2[i] ? negative_one : one;
        }
    }
    return one;
}

size_t strlen(const char *s){
    const char *p = s;
    while (*p++);
    return p - s - one;
}
size_t strnlen(const char *s, size_t size){
    const char *p = s;
    while (size-- && *p) p++;
    return p - s;
}
