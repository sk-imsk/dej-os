/*
 * Hardware abstraction for x86 init stuff
 * like gtd idt yk yk
 */
#include <dej/cpu.h>


extern void load_gdt(void);
extern void idt_init(void);

void HaCpuSpinup(bool is_bsp){
	cpu_stop_interrupts();

	load_gdt();
	idt_init();

	if (!is_bsp){
		cpu_enable_interrupts();
	}
}
