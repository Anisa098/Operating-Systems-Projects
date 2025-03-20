#include <stdint.h>
#include "interrupt.h"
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

extern void remap_pic();
extern struct ppage *get_kernel_pages(uint32_t start, uint32_t end);
extern struct ppage *get_stack_pages();
extern struct page_directory_entry pd[1024];


extern void test_page_allocator(); //HW3- calling test for page allocator

//struct video_buf {
  // char ascii;
  // char color;
//};

void main() {

struct video_buf*vram = (struct video_buf*)0xb8000;  
 
//HW2 functions
load_gdt();
remap_pic();
init_idt();
asm("sti");

//HW4 Main Code
extern uint32_t _end_kernel;
 	extern struct page_directory_entry pd[PAGE_TABLE_ENTRIES];
 	uint32_t addr;
 	struct ppage p;
 	for (addr = 0x100000; addr < &_end_kernel; addr+= 0x1000) {
 	p.next = NULL;
 	p.prev = NULL;
 	p.physical_addr = addr;
     	map_pages((void*)addr, &p, pd);
	esp_printf(putc, "Mapped Kernel VA: 0x%x -> PA: 0x%x\n", addr, p.physical_addr);

 	}
	//indetify the map stack
	uint32_t esp;
	asm("mov %%esp,%0" : "=r" (esp));
	p.physical_addr = esp;
	map_pages(esp, &p, pd);
	esp_printf(putc, "Mapped Stack VA: 0x%x -> PA: 0x%x\n", esp, p.physical_addr);
    
	// Identity map the video buffer
	struct ppage video_page;
	video_page.next = NULL;
	video_page.prev = NULL;
	video_page.physical_addr = 0xB8000;
	map_pages((void *)0xB8000, &video_page, pd);
	esp_printf(putc, "Mapped Video VA: 0xB8000 -> PA: 0xB8000\n");

	loadPageDirectory(pd);

	// Enable Paging
	asm("mov %cr0, %eax\n"
    	"or $0x80000001,%eax\n"
    	"mov %eax,%cr0");
	enable_paging();
	esp_printf(putc, "homework 4 map pages function works correctly!");
}

//Call the Page Frame Allocator
//test_page_allocator();

// Identity Mapping Setup
/*	extern char _end_kernel;
	struct ppage *kernel_pages = get_kernel_pages(0x100000, (uint32_t)&_end_kernel);
	struct ppage *stack_pages = get_stack_pages();
	struct ppage video_page = { .frame = 0xB8000 >> 12, .next = NULL, .prev = NULL };

   // Identity map kernel memory
	map_pages((void *)0x100000, kernel_pages, pd);
*/
	// Identity map the video buffer at 0xB8000
	// map_pages((void *)0xB8000, &video_page, pd);

	// Identity map the stack
	//uint32_t esp;
	//asm("mov %%esp, %0" : "=r"(esp));
	//map_pages((void *)esp, stack_pages, pd);

	// Load page directory and enable paging
  //  load_page_directory(pd);
   // enable_paging();



// --- Test 5: Screen scrolling output ---
//int line = 0;
//while(1){
  //  	esp_printf(putc, "This is line %d\n", line++);
  //}

/* --- Test 1: Execution level ---  
print_execution_level();  
while (1) break;
*/
 
/* --- Test 2: Manual buffer manipulation ---
vram[0].ascii = 'a';  
vram[0].color = 7;  
vram[1].ascii = 'b';  
vram[1].color = 7;  
while (1) break;  
*/

/*
// --- Test 3: Simple output with putc ---  
putc('H');  putc('e');  putc('l');  putc('l');  putc('o');  putc('\n');  
while (1) break;  
*/

/* --- Test 4: ESP printf ---
esp_printf(putc, "ESP printf test: The answer is %d\n", 42);  
while (1) break;
*/

//--Getting the KEYBOARD MAP ready

//extern char keyboard_map[128];
//while(1){
//	uint8_t status = inb(0x64);
//}
// --- Test 5: Keyboard input handling ---  
/*while (1) {  
uint8_t status = inb(0x64);  

if (status & 1) {  
uint8_t scancode = inb(0x60);
char ascii = keyboard_map[scancode];
putc(ascii);
}
char output = queue_remove();
if (output){
	putc(output);
 	}
}
*/

/* --- Test 5: Screen scrolling output ---
int line = 0;
while(1){
    	esp_printf(putc, "This is line %d\n", line++);
  }
*/



