#include "mmu.h"

// array of 1024 page directory entries
// array of 1024 page table entries
// alinging both structs to 4096kb boundary
// The size of array and boundary declared in mmu.h
struct page_directory_entry pd[PAGE_TABLE_ENTRIES] __attribute__((aligned(PAGE_SIZE)));
struct page pt[PAGE_TABLE_ENTRIES] __attribute__((aligned(PAGE_SIZE)));



//map_pages function that maps a list of physical pages to a specified virtual address. The list of physical pages comesfrom the page frame allocator.
void *map_pages(void *vaddr, struct ppage *pglist, struct page_directory_entry *pd) {
  uint32_t virtual_addr = (uint32_t)vaddr;
  struct ppage *current_page = pglist;
  uint32_t pd_index = virtual_addr >> 22; // Page Directory Index shifts most significant 10 bits 22-31
  uint32_t pt_index = (virtual_addr >> 12) &0x3FF; // Page Table Index shifts leasts significant 10 bits 12-21
                     	 
 
  if(!pd[pd_index].present) { // if page directory is not present, sets up mapping and links to pt
  	pd[pd_index].frame = ((uint32_t)&pt) >> 12;
  	pd[pd_index].present = 1; // marking entry as present
  	pd[pd_index].rw = 1; // enables read write access
  	pd[pd_index].user = 1;
  }

  while (current_page) { // mapping physical pages to table
  	pt[pt_index].frame = (int) current_page->physical_addr >> 12;
  	pt[pt_index].present = 1; // marking entry as present
  	pt[pt_index].rw = 1; // enables read write access
      	pt[pt_index].user = 1;
  	current_page = current_page->next; // iterating through physical page structures
  	pt_index++;

  	if(pt_index >= PAGE_TABLE_ENTRIES) break; // if the pt index is full, break
  }
  return vaddr;
}

void loadPageDirectory(struct page_directory_entry *pd) {
   asm("mov %0, %%cr3"
     	:
     	: "r" (pd)
     	:);
}

void enable_paging() {
   asm("mov %cr0, %eax\n"
    	"or $0x80000001,%eax\n"
    	"mov %eax, %cr0");
}

