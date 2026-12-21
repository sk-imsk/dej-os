#include <stdint.h>
#include <stdatomic.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdbit.h>
#include <stdarg.h>



#define likely(x)   __builtin_expect(!!(x), 1)
#define unlikely(x) __builtin_expect(!!(x), 0)
