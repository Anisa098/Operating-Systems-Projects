#include "system.h"
#include "screenhw1.h" // For putc and print_string

void print_execution_level() { 
    int exec_level;
    asm volatile("mov %%cs, %0" : "=r"(exec_level)); // Inline assembly to read cs
    int privilege_level = exec_level & 0x3; // Extract privilege level (bits 0-1)

    // Output the result using screen functions
    print_string("Current execution level: Ring ");
    putc('0' + privilege_level);
    putc('\n');
}

