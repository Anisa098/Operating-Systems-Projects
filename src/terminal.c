#include "terminal.h"
#include <string.h>
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25
int offset = 0;


unsigned char keyboard_map[128] =
{
   0,  27, '1', '2', '3', '4', '5', '6', '7', '8',     /* 9 */
 '9', '0', '-', '=', '\b',     /* Backspace */
 '\t',                 /* Tab */
 'q', 'w', 'e', 'r',   /* 19 */
 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n', /* Enter key */
   0,                  /* 29   - Control */
 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';',     /* 39 */
'\'', '`',   0,                /* Left shift */
'\\', 'z', 'x', 'c', 'v', 'b', 'n',                    /* 49 */
 'm', ',', '.', '/',   0,                              /* Right shift */
 '*',
   0,  /* Alt */
 ' ',  /* Space bar */
   0,  /* Caps lock */
   0,  /* 59 - F1 key ... > */
   0,   0,   0,   0,   0,   0,   0,   0,  
   0,  /* < ... F10 */
   0,  /* 69 - Num lock*/
   0,  /* Scroll Lock */
   0,  /* Home key */
   0,  /* Up Arrow */
   0,  /* Page Up */
 '-',
   0,  /* Left Arrow */
   0,  
   0,  /* Right Arrow */
 '+',
   0,  /* 79 - End key*/
   0,  /* Down Arrow */
   0,  /* Page Down */
   0,  /* Insert Key */
   0,  /* Delete Key */
   0,   0,   0,  
   0,  /* F11 Key */
   0,  /* F12 Key */
   0,  /* All other keys are undefined */
};





int putc(int data) {
struct video_buf *vram = (struct video_buf *)0xb8000;
if(data == '\n') {
   offset+= SCREEN_WIDTH - (offset % SCREEN_WIDTH);
} else {
 vram[offset].ascii = (char)data;
 vram[offset].color = 7; // Gray text on black background
 offset++;
}
// Scroll if at the bottom of the screen
if (offset >= SCREEN_WIDTH * SCREEN_HEIGHT) {
	scroll_screen();
	offset -= SCREEN_WIDTH;  // Adjust after scrolling
  	}
	return data;
}


void scroll_screen() {
    struct video_buf *vram = (struct video_buf *)0xb8000;

    // Move all rows up by copying each row into the previous row
    for (int i = 0; i < (SCREEN_HEIGHT - 1) * SCREEN_WIDTH; i++) {
        vram[i] = vram[i + SCREEN_WIDTH];
    }

    // Clear the last row
    for (int i = (SCREEN_HEIGHT - 1) * SCREEN_WIDTH; i < SCREEN_HEIGHT * SCREEN_WIDTH; i++) {
        vram[i].ascii = ' ';
        vram[i].color = 7;  // Gray text on black background
    }
} 

