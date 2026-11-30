#include "vga.h"

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
/* con trỏ tới ô đầu tiên của màn hình */
static volatile uint16_t * const VGA = (uint16_t *) 0xB8000;
static int     cur_row   = 0;     /* dòng hiện tại   */
static int     cur_col   = 0;     /* cột hiện tại    */
static uint8_t cur_color_display = 0x17;  /* màu màn hình hiện tại    */
static uint8_t cur_color_char = 0x1F;

void clear(void){
    for(int r = 0; r < VGA_HEIGHT; r++){
        for(int c = 0; c < VGA_WIDTH; c++){
            *(VGA + (r * VGA_WIDTH + c)) = 0x20 | (cur_color_display << 8);
        }
    }
    cur_row = 0;
    cur_col = 0;
}

void putchar(char c){
    if(cur_row >= VGA_HEIGHT) return;
    if(c == '\n'){
        cur_row++;
        cur_col = 0;
        return;
    }
    *(VGA + (cur_row * VGA_WIDTH + cur_col)) = (uint8_t)c | (cur_color_char << 8);
    cur_col++;
    if(cur_col >= VGA_WIDTH){
        cur_row++;
        cur_col = cur_col % VGA_WIDTH;
    }
}

void print(const char* s){
    for(int i = 0; s[i] != '\0'; i++){
        putchar(*(s + i));
    }
}

void set_color(uint8_t color){
    cur_color_char = color;
}

void set_cursor(int row, int col){
    cur_row = (row % VGA_HEIGHT + VGA_HEIGHT) % VGA_HEIGHT;
    cur_col = (col % VGA_WIDTH + VGA_WIDTH) % VGA_WIDTH;
}

void print_dec(uint32_t num){
    if(num == 0){
        putchar('0');
        return;
    }
    char text[20];
    int cnt = 1;
    while(num != 0){
        text[cnt] = num % 10 + '0';
        num /= 10;
        cnt++;
    }
    cnt--;
    while(cnt >= 1){
        putchar(text[cnt]);
        cnt--;
    }
}