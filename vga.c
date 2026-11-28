#include "vga.h"

/* con trỏ tới ô đầu tiên của màn hình */
static volatile uint16_t * const VGA = (uint16_t *) 0xB8000;
static int     cur_row   = 0;     /* dòng hiện tại   */
static int     cur_col   = 0;     /* cột hiện tại    */
static uint16_t cur_color_display = 0x1700;  /* màu màn hình hiện tại    */
static uint16_t cur_color_char = 0x1F00; /* màu chữ hiện tại */
static char* msg = "Hello, wellcome to my kernel";

void clear(void){
    for(int r = 0; r < 25; r++){
        for(int c = 0; c < 80; c++){
            *(VGA + (r * 80 + c)) = 0x20 | cur_color_display;
        }
    }
    cur_row = 0;
    cur_col = 0;
}

void draw(void){
    for(int i = 0; msg[i] != '\0'; i++){
        *(VGA + i) = msg[i] | cur_color_char;
    }
}