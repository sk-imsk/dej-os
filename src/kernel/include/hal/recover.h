#include <dej/kernel.h>
#include <limine.h>


/*
 * status codes for recovery (so we can know what to do )
 */
#define LIMINE_RQ_FAILED 1
#define ENTRY_TWICE 2
#define NO_MEMORY 3
#define NO_IO 4    // io device is missing


[[noreturn]] void HaRecover(uint8_t status);
[[noreturn]] void _HaRecover(uint8_t status, struct limine_module_response *re_response, struct limine_memmap_response *, struct limine_framebuffer_response *);
