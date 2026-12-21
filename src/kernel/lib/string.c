#include <stddef.h>
#include <stdint.h>
#include <dej/numbers.h>
#include <dej/errno.h>
#include <dej/size.h>
#include <dej/kernel.h>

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

ssize_t strscpy(char *restrict dst, const char *restrict src, size_t count) {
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



static const char fmt_hex_chars[] = "0123456789abcdef";

enum fmt_state
{
    FMT_STATE_NORMAL = 0,
    FMT_STATE_LENGTH,
    FMT_STATE_LENGTH_SHORT,
    FMT_STATE_LENGTH_LONG,
    FMT_STATE_SPEC
};

enum fmt_length
{
    FMT_LEN_DEFAULT = 0,
    FMT_LEN_HH,
    FMT_LEN_H,
    FMT_LEN_L,
    FMT_LEN_LL
};

struct fmt_sink
{
    char *buf;
    size_t cap;   /* total buffer size passed to snprintf */
    size_t count; /* total chars that would be written (excluding '\0') */
};

static void fmt_putc(struct fmt_sink *sink, char c)
{
    if (sink->buf != NULL && sink->cap > 0 && sink->count < sink->cap - 1)
    {
        sink->buf[sink->count] = c;
    }
    sink->count++;
}

static void fmt_puts(struct fmt_sink *sink, const char *s)
{
    if (s == NULL)
    {
        s = "(null)";
    }
    while (*s)
    {
        fmt_putc(sink, *s++);
    }
}

static void fmt_unsigned(struct fmt_sink *sink, unsigned long long number, int radix)
{
    char buffer[65];
    int pos = 0;

    do
    {
        unsigned long long rem = number % (unsigned long long)radix;
        number /= (unsigned long long)radix;
        buffer[pos++] = fmt_hex_chars[rem];
    } while (number > 0);

    while (--pos >= 0)
    {
        fmt_putc(sink, buffer[pos]);
    }
}

static void fmt_signed(struct fmt_sink *sink, long long number, int radix)
{
    if (number < 0)
    {
        fmt_putc(sink, '-');
        unsigned long long mag = 0ULL - (unsigned long long)number;
        fmt_unsigned(sink, mag, radix);
    }
    else
    {
        fmt_unsigned(sink, (unsigned long long)number, radix);
    }
}

int vsnprintf(char *buf, size_t size, const char *fmt, va_list args)
{
    struct fmt_sink sink = {
        .buf = buf,
        .cap = size,
        .count = 0,
    };

    enum fmt_state state = FMT_STATE_NORMAL;
    enum fmt_length length = FMT_LEN_DEFAULT;
    int radix = 10;
    bool sign = false;
    bool number = false;

    while (*fmt)
    {
        switch (state)
        {
            case FMT_STATE_NORMAL:
                switch (*fmt)
                {
                    case '%':
                        state = FMT_STATE_LENGTH;
                        break;
                    default:
                        fmt_putc(&sink, *fmt);
                        break;
                }
                break;

            case FMT_STATE_LENGTH:
                switch (*fmt)
                {
                    case 'h':
                        length = FMT_LEN_H;
                        state = FMT_STATE_LENGTH_SHORT;
                        break;
                    case 'l':
                        length = FMT_LEN_L;
                        state = FMT_STATE_LENGTH_LONG;
                        break;
                    default:
                        goto fmt_parse_spec;
                }
                break;

            case FMT_STATE_LENGTH_SHORT:
                if (*fmt == 'h')
                {
                    length = FMT_LEN_HH;
                    state = FMT_STATE_SPEC;
                }
                else
                {
                    goto fmt_parse_spec;
                }
                break;

            case FMT_STATE_LENGTH_LONG:
                if (*fmt == 'l')
                {
                    length = FMT_LEN_LL;
                    state = FMT_STATE_SPEC;
                }
                else
                {
                    goto fmt_parse_spec;
                }
                break;

            case FMT_STATE_SPEC:
            fmt_parse_spec:
                switch (*fmt)
                {
                    case 'c':
                        fmt_putc(&sink, (char)va_arg(args, int));
                        break;

                    case 's':
                        fmt_puts(&sink, va_arg(args, const char *));
                        break;

                    case '%':
                        fmt_putc(&sink, '%');
                        break;

                    case 'd':
                    case 'i':
                        radix = 10;
                        sign = true;
                        number = true;
                        break;

                    case 'u':
                        radix = 10;
                        sign = false;
                        number = true;
                        break;

                    case 'X':
                    case 'x':
                    case 'p':
                    {
                        uintptr_t ptr_val = (uintptr_t)va_arg(args, void *);
                        fmt_puts(&sink, "0x");
                        fmt_unsigned(&sink, (unsigned long long)ptr_val, 16);
                        break;
                    }

                    case 'o':
                        radix = 8;
                        sign = false;
                        number = true;
                        break;

                    default:
                        break;
                }

                if (number)
                {
                    if (sign)
                    {
                        switch (length)
                        {
                            case FMT_LEN_HH:
                            case FMT_LEN_H:
                            case FMT_LEN_DEFAULT:
                                fmt_signed(&sink, va_arg(args, int), radix);
                                break;

                            case FMT_LEN_L:
                                fmt_signed(&sink, va_arg(args, long), radix);
                                break;

                            case FMT_LEN_LL:
                                fmt_signed(&sink, va_arg(args, long long), radix);
                                break;
                        }
                    }
                    else
                    {
                        switch (length)
                        {
                            case FMT_LEN_HH:
                            case FMT_LEN_H:
                            case FMT_LEN_DEFAULT:
                                fmt_unsigned(&sink, va_arg(args, unsigned int), radix);
                                break;

                            case FMT_LEN_L:
                                fmt_unsigned(&sink, va_arg(args, unsigned long), radix);
                                break;

                            case FMT_LEN_LL:
                                fmt_unsigned(&sink, va_arg(args, unsigned long long), radix);
                                break;
                        }
                    }
                }

                state = FMT_STATE_NORMAL;
                length = FMT_LEN_DEFAULT;
                radix = 10;
                sign = false;
                number = false;
                break;
        }

        fmt++;
    }

    if (sink.buf != NULL && sink.cap > 0)
    {
        size_t term = (sink.count < sink.cap - 1) ? sink.count : (sink.cap - 1);
        sink.buf[term] = '\0';
    }

    return (int)sink.count;
}

int snprintf(char *buf, size_t size, const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    int ret = vsnprintf(buf, size, fmt, args);
    va_end(args);
    return ret;
}
