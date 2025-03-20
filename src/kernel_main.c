#include <stdint.h>
#include "interrupt.h" // Add in from his video!
#include "terminal.h"
#include "rprintf.h"
#include "queue.h"
#include "page.h"
#include "mmu.h"

#define MULTIBOOT2_HEADER_MAGIC     	0xe85250d6



const unsigned int multiboot_header[]  __attribute__((section(".multiboot"))) = {MULTIBOOT2_HEADER_MAGIC, 0, 16, -(16+MULTIBOOT2_HEADER_MAGIC), 0, 12};

uint8_t inb (uint16_t _port) {
	uint8_t rv;
	__asm__ __volatile__ ("inb %1, %0" : "=a" (rv) : "dN" (_port));
	return rv;
}

uint8_t outb(uint16_t _port, uint8_t val) {
    	uint8_t rv;
    	__asm__ __volatile__ ("outb %0, %1" : : "a" (val), "dN"(_port));
    	return rv;
}

/*struct video_buf {
  char ascii;
  char color;
};
*/

extern void test_page_allocator(); //HW3- calling test for page allocator 


 void main() {
	struct video_buf *vram = (struct video_buf*)0xb8000; // Base address of video mem
	const unsigned char color = 7; // gray text on black background



	load_gdt();
	remap_pic();
	init_idt();
	asm("sti");
            
        // Call the Page Frame Allocator 
        test_page_allocator();

	vram[0].ascii = 'a';
	vram[0].color = 7; // color

	vram[1].ascii = 'b';
	vram[1].color = 7;

	void print_execution_level() {
		esp_printf((func_ptr)putc, "Current execution level is ring %d\n",3);
	}

 	while (1) {
   	putc('A');
   	putc('n');
   	putc('i');
   	putc('s');
   	putc('a');
   	putc('\n');
   	break;
 	}

 	print_execution_level();
 	
	int line_number = 0;
 	while(1) {
         	esp_printf((func_ptr)putc, "Line %d: Hello, Anisa!!\n", line_number++);
         	break;
 	}

	// add this in kernel main, so that homework 4 map pages function will work
	 extern uint32_t _end_kernel;
 	extern struct page_directory_entry pd[PAGE_TABLE_ENTRIES];
 	uint32_t addr;
 	struct ppage p;
 	for (addr = 0x100000; addr < &_end_kernel; addr+= 0x1000) {
 		p.next = NULL;
 		p.prev = NULL;
 		p.physical_addr = addr;
     		map_pages((void*)addr, &p, pd);
 	}
	uint32_t esp;
	asm("mov %%esp,%0" : "=r" (esp));
	p.physical_addr = esp;
	map_pages(esp, &p, pd);
	loadPageDirectory(pd);
	esp_printf(putc, "homework 4 map pages function works correctly!");
	enable_paging();


    	extern char keyboard_map[128];
	while(1) {
    	uint8_t status = inb(0x64);

    	if(status & 1) {
        	uint8_t scancode = inb(0x60);
        	char ascii = keyboard_map[scancode];
        	putc(ascii);
	}
	}
 }

