#define QSIZE 128
//#include <stdio.h>
//#include "queue.h"


int t = 0; // Tail (read index) 
int h = 0; // Head (write index)

char queue_data[QSIZE];

void queue_add(char new_data){
	queue_data[h] = new_data;
	h++;
	h = h%QSIZE;
}

char queue_remove(){
	if (h==t){
		return '\0';
	}
	char rv = queue_data[t];
	t++;
	t = t%QSIZE;
	return rv;
}
	
/*int main() {
    printf("Queue Test:\n");

    // Add elements
    queue_add('A');
    queue_add('B');
    queue_add('C');
    queue_add('D');

    // Remove elements and print them
    printf("Removed: %c\n", queue_remove());
    printf("Removed: %c\n", queue_remove());
    printf("Removed: %c\n", queue_remove());
    printf("Removed: %c\n", queue_remove());
    printf("Removed: %c (should be empty)\n", queue_remove());

    return 0;
}*/

