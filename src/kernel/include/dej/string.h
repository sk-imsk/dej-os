#pragma once



#include <stddef.h>
#include <stdint.h>
#include <dej/size.h>

void *memcpy(void *restrict dest, const void *restrict src, size_t n);
void *memset(void *s, int c, size_t n);
void *memmove(void *dest, const void *src, size_t n);
int memcmp(const void *s1, const void *s2, size_t n);
size_t strlen(const char *s);
size_t strnlen(const char *s, size_t size);
ssize_t strscpy(char *dest, const char *src, size_t buf_size);
int    strcmp (const char * s1, const char * s2);
int    strncmp(const char * s1, const char * s2, size_t size);
[[gnu::format(printf, 3, 4)]]
int snprintf(char *restrict buf, size_t maxlen, const char *restrict format, ...);
int vsnprintf(char *restrict buf, size_t maxlen, const char *restrict format, va_list);
