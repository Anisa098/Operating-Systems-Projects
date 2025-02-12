#include <stdint.h>
#include "interrupt.h" // Add in from his video!
#include "terminal.h"
#include "rprintf.h"
#include "queue.h"


#define MULTIBOOT2_HEADER_MAGIC         0xe85250d6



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
 
 void main() {
    struct video_buf *vram = (struct video_buf*)0xb8000; // Base address of video mem
    const unsigned char color = 7; // gray text on black background
    

   
    load_gdt();
    remap_pic();
    init_idt();
    asm("sti"); 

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

