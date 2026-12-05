#include <dej/kernel.h>
/*
 * size.h
 * size stuff
 */


#define KiB(n) ((n) * 1024ull)
#define MiB(n) (KiB(n) * 1024ull)
#define GiB(n) (MiB(n) * 1024ull)
#define Tib(n) (GiB(n) * 1024ull)
#define KB(n) ((n) * 1024ull)
#define MB(n) (KB(n) * 1024ull)
#define GB(n) (MB(n) * 1024ull)
#define PB(n)  (TB(n) * 1024ull)

typedef int64_t ssize_t;       // bc for some reason ssize_t is posix only (but i have it)


#define align_up(address, align) __builtin_align_up((address), (align))
#define align_down(address, align) __builtin_align_down((address), (align))
