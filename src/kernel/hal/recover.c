#include <hal/recover.h>
#include <dej/cpu.h>
#include <dej/numbers.h>
#include <dej/log.h>
#include <dej/string.h>



[[noreturn]] extern void jump_to_re(void *, uint8_t status, struct limine_memmap_response * m, struct limine_framebuffer_response * fb);


struct limine_module_response *g_re_response = {0};
struct limine_memmap_response * g_m = {0};
struct limine_framebuffer_response * g_fb = {0};

void init(struct limine_module_response *re_response, struct limine_memmap_response * m, struct limine_framebuffer_response * fb){
	g_re_response = re_response;
	g_fb = fb;
	g_m = m;
}

[[noreturn]] void HaRecover(uint8_t status){
	_HaRecover(status, g_re_response, g_m, g_fb);
}

[[noreturn]] void _HaRecover(uint8_t status, struct limine_module_response *re_response, struct limine_memmap_response * m, struct limine_framebuffer_response * fb){

	goto hcf;	// because its broken or some bs

	struct limine_file *ptr_to_recovery = nullptr;
	if (!re_response){
		goto hcf;	// cooked
	}

	for (uint64_t i = 0; i < re_response->module_count; i++){
		bool no = strncmp("recovery_env", re_response->modules[i]->string, 13);
		if (!no) break;
		ptr_to_recovery = re_response->modules[i];
	}


	jump_to_re(ptr_to_recovery->address, status, m, fb);

hcf:
	while (1) cpu_stop(); // if we get here we r fucked
}
