#ifndef VGA_H
#define VGA_H          /* chống include 2 lần */

#include <stdint.h>

void draw(void);
void clear(void);
void putchar(char c);
void print(const char *s);
void set_color(uint8_t color);
void set_cursor(int row, int col);

#endif