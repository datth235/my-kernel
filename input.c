#include "input.h"
#include "io.h"
#include "mouse.h"
#include "keyboard.h"

static void chuyen_cho_chuot(uint8_t byte){
    if(doc_goi(byte) == 1) mouse_update();
}

static void chuyen_cho_phim(uint8_t scancode){
    (void)scancode;
}

void input_xu_ly(void){
    uint8_t bit = inb(0x64);
    if((bit & 1 ) == 0) return;           // kiem tra co thu k
    uint8_t byte = inb(0x60);
    if((bit & 32) != 0) chuyen_cho_chuot(byte);   
    else chuyen_cho_phim(byte);  
}
