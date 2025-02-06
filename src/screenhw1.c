
#include "screenhw1.h"
#include <stdint.h>

#define VIDEO_MEMORY 0xB8000
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25

int offset = 0;

//static int cursor_x = 0;
//static int cursor_y = 0;

//void scroll_screen();

void putc(int data) { 
    struct video_buf *vram = (struct video_buf *)0xb8000;
    vram[offset].ascii = (char)data;
    vram[offset].color = 7; // Gray text on black background
    offset++;

    // Move to the next line if the end of the row is reached
    if (offset % SCREEN_WIDTH == 0) {
        offset += SCREEN_WIDTH - (offset % SCREEN_WIDTH);
    }

    // Scroll if at the bottom of the screen
    if (offset >= SCREEN_WIDTH * SCREEN_HEIGHT) {
        scroll_screen();
        offset -= SCREEN_WIDTH;  // Adjust after scrolling
    }
}

void scroll_screen() {
    struct video_buf *vram = (struct video_buf *)0xb8000;
    
    // Move each row up
    for (int i = 0; i < (SCREEN_HEIGHT - 1) * SCREEN_WIDTH; i++) {
        vram[i] = vram[i + SCREEN_WIDTH];
    }

    // Clear the last line
    for (int i = (SCREEN_HEIGHT - 1) * SCREEN_WIDTH; i < SCREEN_HEIGHT * SCREEN_WIDTH; i++) {
        vram[i].ascii = ' ';
        vram[i].color = 7;
    }
}





