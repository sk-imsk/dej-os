#include <hal/recover.h>
#include <dej/cpu.h>
#include <dej/numbers.h>
#include <dej/log.h>

static const char mod[] = "Recovery";

_Noreturn void HaRecover(uint8_t status){

	switch (status){
        	case zero:
            		log_crit(mod, "A unexpected error occured");
            		break;
         	case LIMINE_RQ_FAILED:
            		log_crit(mod, "The version of the kernel is not supported on the hardware");
              		break;
          	case ENTRY_TWICE:
           		log_crit(mod, "The kernel entered in a incorrect state");
             		break;
           	case NO_MEMORY:
            		log_crit(mod, "There is not enough memory to load the kernel");
              		break;
    }
	while (true) cpu_stop();
}
