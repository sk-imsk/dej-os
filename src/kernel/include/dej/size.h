#pragma once
#include <dej/kernel.h>
/*
 * size.h
 * size stuff
 */


#define KiB(n) ((n) * 1024ull)
#define MiB(n) (KiB(n) * 1024ull)
#define GiB(n) (MiB(n) * 1024ull)
#define Tib(n) (GiB(n) * 1024ull)
#define PiB(n) (TiB(n) * 1024ull)
#define EiB(n) (PiB(n) * 1024ull)
#define ZiB(n) (EiB(n) * 1024ull)
#define YiB(n) (ZiB(n) * 1024ull)
#define KB(n) ((n) * 1000ull)
#define MB(n) (KB(n) * 1000ull)
#define GB(n) (MB(n) * 1000ull)
#define TB(n)  (GB(n) * 1000ull)
#define PB(n)  (TB(n) * 1000ull)
#define EB(n)  (PB(n) * 1000ull)
#define ZB(n)  (EB(n) * 1000ull)
#define YB(n)  (ZB(n) * 1000ull)

typedef int64_t ssize_t;       // bc for some reason ssize_t is posix only (but i have it)


#define align_up(address, align) __builtin_align_up((address), (align))
#define align_down(address, align) __builtin_align_down((address), (align))
