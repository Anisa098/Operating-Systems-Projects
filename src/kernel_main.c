
#include <stdint.h>
#include "rprintf.h"

#define MULTIBOOT2_HEADER_MAGIC         0xe85250d6

// VGA video memory base address
#define VIDEO_MEMORY	0xB8000 
#define SCREEN_WIDTH	80	// Number of columns in the terminal
#define SCREEN_HEIGHT	25	// Number of rows in the terminal
#define VIDEO_END	(VIDEO_MEMORY + SCREEN_WIDTH * SCREEN_HEIGHT *2)

// These are global variables for the video buffer and text 
unsigned char *videoBufferAddress;
unsigned char colorCode;

// Cursor position tracking variables 
int cursor_x = 0, cursor_y = 0;

// Fuctions Protypes
void putcHelper(unsigned char asciiCode, unsigned char color); 
void putc(int data);
void shiftRows();
void clearLastRow();
void moveCursor(int x, int y);
void updateCursorPos();


// Multiboot header this is required for the bootloaders like the GRUB 
const unsigned int multiboot_header[]  __attribute__((section(".multiboot"))) = {
	MULTIBOOT2_HEADER_MAGIC, 0, 16, -(16+MULTIBOOT2_HEADER_MAGIC), 0, 12
};

// Reads a byte from an IO port which is used for keyboard input
// Function to read a byte from a port
uint8_t inb(uint16_t port) {
    uint8_t rv;
    __asm__ __volatile__("inb %1, %0" : "=a"(rv) : "Nd"(port));
    return rv;
}





// Kernel entry point
void main() {
    // Initialize video memory base address and text color 
    videoBufferAddress = (unsigned char*) VIDEO_MEMORY;
    colorCode = 7; // Gives Gray text on black background
    cursor_x = 0;
    cursor_y = 0;

    // Print the mutiple test strings check scrolling behavior
    for (int i = 0; i < 12; i++){
	    esp_printf(putc, "To whom this may consider this is a fun string!!");
	    esp_printf(putc, "This is a very longgggggggggggggggggggggggggggggggggggggggggggggggggggggggg string.");
	    esp_printf(putc, "Coding fuels the mind!");

    }

    // Infinite loop to handle keyboard input which is not fully implemented
    while (1) {
        uint8_t status = inb(0x64); // Read keyboard status
        if (status & 1) {           // Check if data is available
            uint8_t scancode = inb(0x60); // Read the scancode
            // Handle keyboard input (optional)
        }
    }
}

// This function is to write a single character to the screen at the current cursor position
void putcHelper(unsigned char asciiCode, unsigned char color){
	if (asciiCode == '\n'){
		// Handle newline which would move the cursor to next line and reset column position
		cursor_x = 0;
		cursor_y++;
	} else {
		// Calculate the memory offset where the character should be placed
		int offset = (cursor_y * SCREEN_WIDTH + cursor_x) *2;
		unsigned char *location = (unsigned char *)(VIDEO_MEMORY + offset);

		// Write the character and its color attribute to video memory
		*location = asciiCode;
		*(location +1) = color; 

		// Move the cursor foward
		cursor_x++;
	}
	
	// If it is reached at the end of the row, move to the next line
	if (cursor_x >= SCREEN_WIDTH){
		cursor_x = 0;
		cursor_y++;
	}

	// If it reach to the last row, trigger the screen scrolling 
	if (cursor_y >= SCREEN_HEIGHT){
		shiftRows();	     	      // Move all lines up
		clearLastRow();		      // Clear last row
		cursor_y = SCREEN_HEIGHT - 1; // Keep cursor in the last row 
	}

	//Update the cursor position in memory
	updateCursorPos();
}



// Function to write a chacacter using putcHelper
void putc(int data){
	putcHelper((unsigned char)data, colorCode);
}



// Function to shift all the rows up by one when screen reaches the bottom
void shiftRows(){
	for (int y = 1; y < SCREEN_HEIGHT; y++) // Start from second row
	     for (int x = 0; x < SCREEN_WIDTH; x++){
		     // Calculate soruce and destination memory offsets
		     int src_offset = (y * SCREEN_WIDTH + x) * 2; 
		     int dest_offset = ((y-1) * SCREEN_WIDTH + x) * 2;

		     // Copy character and attributes from the source to destination
		     unsigned char *src = (unsigned char *)(VIDEO_MEMORY + src_offset);
		     unsigned char *dest = (unsigned char *)(VIDEO_MEMORY + dest_offset);

		     *dest = *src; // Copy the character
		     *(dest + 1) = *(src + 1); //Copy the color attribute
		}
}

// Function to clear the last row after shifting 
void clearLastRow(){
	int offset = (SCREEN_HEIGHT - 1) * SCREEN_WIDTH * 2; // Offset to the last row
	for (int x = 0; x < SCREEN_WIDTH; x++){
		unsigned char *location = (unsigned char *)(VIDEO_MEMORY + offset + x * 2);
		*location = ' ';		// Replace with the space character 
		*(location + 1) = colorCode; 	// Keep text color consistent
		}
}

// Function to update video buffer pointer based on cursor position
void updateCursorPos(){
	videoBufferAddress = (unsigned char *)(VIDEO_MEMORY + (cursor_y * SCREEN_WIDTH + cursor_x) * 2);
}






