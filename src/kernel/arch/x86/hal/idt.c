#include <dej/kernel.h>
#include <hal/quit.h>
#include <dej/log.h>
#include <dej/cpu.h>


struct [[gnu::packed]] idt_entry {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t  ist;
    uint8_t  type_attr;

    uint16_t offset_mid;
    uint32_t offset_high;
    uint32_t reserved;     // Must be 0
} ;



struct [[gnu::packed]] idt_ptr {
	uint16_t limit;
	uint64_t base;
} ;


extern void load_idt_asm(const struct idt_ptr *ptr);
extern void isr0_default(void);
extern void page_fault_stub(void);

void isr0_default_quit(void){

	early_strlog("idt", "Hey bro we cooked");


	//HaQuit("Unhandled exception", KERNEL_UNHANDLED_EXCEPTION);
}

static struct idt_entry idt[256];
static struct idt_ptr idt_descriptor;


static void idt_set_gate(int vec, uint64_t handler, uint16_t selector, uint8_t ist, uint8_t type_attr) {
    idt[vec].offset_low  = (uint16_t)(handler & 0xFFFFULL);
    idt[vec].selector    = selector;
    idt[vec].ist         = ist & 0x07;
    idt[vec].type_attr   = type_attr;
    idt[vec].offset_mid  = (uint16_t)((handler >> 16) & 0xFFFFULL);
    idt[vec].offset_high = (uint32_t)((handler >> 32) & 0xFFFFFFFFULL);
    idt[vec].reserved    = 0;
}


void idt_init(void) {
    for (int i = 0; i < 256; i++) {
        // Point all 256 vectors to a catch-all stub first so nothing is unmapped
        idt_set_gate(i, (uint64_t)isr0_default, 0x08, 0, 0x8E);
    }

    idt_set_gate(0x0E, (uint64_t)page_fault_stub, 0x08, 0, 0x8E);

    idt_descriptor.limit = (uint16_t)(sizeof(idt) - 1);
    idt_descriptor.base  = (uint64_t)&idt[0];

    load_idt_asm(&idt_descriptor);

}
