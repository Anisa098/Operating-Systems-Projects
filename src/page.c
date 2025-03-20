#include <stdio.h>  // For printf
#include "page.h"
#include <stddef.h>
#include <stdint.h>
#define NUM_PAGES 128
#define KERNEL_END ((uintptr_t)&_end)



struct ppage physical_page_array[NUM_PAGES];
struct ppage *free_list_head = NULL;  // Renamed from free_physical_pages
extern char _end_kernel;
void init_pfa_list(void) {
	uintptr_t ffp = ((uintptr_t)&_end_kernel & 0xFFFFF000) + 0x1000;
	for (int i = 0; i < NUM_PAGES; i++) {
    	physical_page_array[i].physical_addr = (void *)(ffp + (i * 0x1000));    	physical_page_array[i].next = (i < NUM_PAGES - 1) ? &physical_page_array[i + 1] : NULL;
    	physical_page_array[i].prev = (i > 0) ? &physical_page_array[i - 1] : NULL;
	}
	free_list_head = &physical_page_array[0];
}

struct ppage *allocate_physical_pages(unsigned int npages) {
	if (free_list_head == NULL) return NULL;

	struct ppage *allocd_list = free_list_head;
	struct ppage *current = free_list_head;

	for (unsigned int i = 1; i < npages && current->next; i++) {
    	current = current->next;
	}

	free_list_head = current->next;

	if (free_list_head)
    	free_list_head->prev = NULL;

	current->next = NULL;
	return allocd_list;
}
void free_physical_pages(struct ppage *ppage_list) {
	if (!ppage_list) return;

	struct ppage *current = ppage_list;
	esp_printf(putc, "Freeing pages: ");
    
	while (current) {  // Traverse the entire linked list
    	esp_printf(putc, "%x -> ", current->physical_addr);
    	current = current->next;
	}
	esp_printf(putc, "NULL\n");

	// Free the pages
	current = ppage_list;
	while (current->next) {
    	current = current->next;
	}
	current->next = free_list_head;
	free_list_head = ppage_list;
    
    
}

void test_page_allocator(void) {
	esp_printf(putc, "Initializing Page Frame Allocator...\n");
	init_pfa_list();
	esp_printf(putc, "\n");
	esp_printf(putc, "Allocating 3 pages...\n");

	struct ppage *alloc1 = allocate_physical_pages(3);
	if (alloc1) {
        	esp_printf(putc, "Allocated page at address %x\n", alloc1->physical_addr);
	struct ppage *test = alloc1->next;
    	esp_printf(putc, "Allocated page at address %x\n", test->physical_addr);
    	test = test->next;
	esp_printf(putc, "Allocated page at address %x\n", test->physical_addr);

	}
	esp_printf(putc,"\n");
	esp_printf(putc, "Allocating 3 pages...\n");
	struct ppage *alloc2 = allocate_physical_pages(3);
    	if (alloc2) {
            	esp_printf(putc, "Allocated page at address %x\n", alloc2->physical_addr);
    	struct ppage *test = alloc2->next;
    	esp_printf(putc, "Allocated page at address %x\n", test->physical_addr);
    	test = test->next;
	esp_printf(putc, "Allocated page at address %x\n", test->physical_addr);
    	}
	esp_printf(putc, "\n");
	// Add free_physical_pages() here after allocations are printed
    	esp_printf(putc, "Freeing allocated pages starting at address %x\n",alloc1->physical_addr);
    	free_physical_pages(alloc1);
    	esp_printf(putc, "Pages freed successfully starting at address %x\n", alloc1->physical_addr);
       	 
    	esp_printf(putc, "\n");
	// Add free_physical_pages() here after allocations are printed
	esp_printf(putc, "Freeing allocated pages starting at address %x\n", alloc2->physical_addr);
	free_physical_pages(alloc2);
	esp_printf(putc, "Pages freed successfully starting at address %x\n", alloc2 ->physical_addr);



	/*else {
	esp_printf(putc, "Allocation failed!\n");
	esp_printf(putc, "Freeing allocated pages...\n");
	free_physical_pages(alloc1);
	esp_printf(putc, "Pages freed successfully.\n");
	}*/
}

