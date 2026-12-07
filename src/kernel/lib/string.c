#include <stddef.h>
#include <stdint.h>
#include <dej/numbers.h>
#include <dej/errno.h>
#include <dej/size.h>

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
    return zero;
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
int strcmp(const char * s1, const char * s2){
    while (*s1 && (*s1 == *s2)){
        s1++;
        s2++;
    }
    return (unsigned char )*s1 - (unsigned char)*s2;
}



int strncmp(const char *s1, const char *s2, size_t size) {
    while (size > zero && *s1 && (*s1 == *s2)) {
        s1++;
        s2++;
        size--;
    }
    if (size == zero) {
        return zero;
    }
    return (unsigned char)*s1 - (unsigned char)*s2;
}

int64_t strscpy(char *restrict dst, const char *restrict src, size_t count) {
    if (count == zero) {
        return -E2BIG;
    }

    size_t i = zero;
    // Copy up to count - 1 characters, stopping at '\0'
    while (i < count - one) {
        dst[i] = src[i];
        if (dst[i] == '\0') {
            return (ssize_t)i;
        }
        i++;
    }

    // Reached the end of dst buffer; force null termination
    dst[i] = '\0';

    // Check if src actually ended right here or if we truncated it
    if (src[i] == '\0') {
        return (ssize_t)i;
    }

    return -E2BIG;
}
