#include <dej/kernel.h>
#include <dej/numbers.h>

#ifdef __x86_64__
void e_logc(char c){
	__asm__ volatile (
        "outb %[val], %[port]"
        :
        : [val] "a" ((uint8_t)c),
          [port] "d" ((uint16_t)one_thousand_and_sixteen)
    );
}
#else
void e_logc(char c){
	(void)c;
	return;
}
#endif
