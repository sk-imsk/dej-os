#include "recover.h"
#include <dej/cpu.h>
#include <dej/numbers.h>
#include <dej/log.h>

static const char mod[] = "Recovery";

_Noreturn void HaRecover(uint8_t status){

    switch (status){
        case zero:
            early_strlog(mod, "A unexpected error occured");
            break;
        case LIMINE_RQ_FAILED:
            early_strlog(mod, "The version of the kernel is not supported on the hardware");
            break;
        case ENTRY_TWICE:
            early_strlog(mod, "The kernel entered in a incorrect state");
            break;
        case NO_MEMORY:
            early_strlog(mod, "There is not enough memory to load the kernel");
            break;
    }
	while (true) cpu_stop();
}
