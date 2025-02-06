#ifndef SCREEN_H
#define SCREEN_H

struct video_buf{
	char ascii;
	char color;
}; 

void putc(int data);
void scroll_screen();
void print_execution_level();

#endif
