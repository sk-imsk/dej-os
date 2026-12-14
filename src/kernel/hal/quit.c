#include <hal/quit.h>
#include <dej/log.h>
#include <dej/cpu.h>

static const char mod[] = "       ";

[[noreturn]] void HaQuit(const char * s, uint16_t code){
	early_pr_info("Panic %s code %i", s, code);
	cpu_stop();

}
