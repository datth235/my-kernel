#ifndef VGA_H
#define VGA_H          /* chống include 2 lần */

#include <stdint.h>
// driver màn hình
void clear(void);
void putchar(char c);
void print(const char *s);
void set_color(uint8_t color);
void set_cursor(int row, int col);
void print_dec(uint32_t num);
void print_hex(uint32_t num);
void dao_mau_o(int hang, int cot);
uint8_t get_row(void);
uint8_t get_col(void);

#endif