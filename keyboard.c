#include "keyboard.h"
#include "vga.h"
#include "io.h"
#include "kstring.h"
#include "mouse.h"

extern char buf[2001];
extern int cursor_idx;

static const char text[128] = {
    /* Hàng số */
    [0x02] = '1', [0x03] = '2', [0x04] = '3', [0x05] = '4', [0x06] = '5',
    [0x07] = '6', [0x08] = '7', [0x09] = '8', [0x0A] = '9', [0x0B] = '0',
    [0x0C] = '-', [0x0D] = '=', [0x0E] = '\b',

    /* Hàng Q W E R T Y */
    [0x10] = 'q', [0x11] = 'w', [0x12] = 'e', [0x13] = 'r', [0x14] = 't',
    [0x15] = 'y', [0x16] = 'u', [0x17] = 'i', [0x18] = 'o', [0x19] = 'p',
    [0x1A] = '[', [0x1B] = ']',
    [0x1C] = '\n',                                  /* Enter */

    /* Hàng A S D F G H */
    [0x1E] = 'a', [0x1F] = 's', [0x20] = 'd', [0x21] = 'f', [0x22] = 'g',
    [0x23] = 'h', [0x24] = 'j', [0x25] = 'k', [0x26] = 'l',
    [0x27] = ';', [0x28] = '\'', [0x29] = '`',
    [0x2B] = '\\',

    /* Hàng Z X C V B N M */
    [0x2C] = 'z', [0x2D] = 'x', [0x2E] = 'c', [0x2F] = 'v', [0x30] = 'b',
    [0x31] = 'n', [0x32] = 'm',
    [0x33] = ',', [0x34] = '.', [0x35] = '/',

    [0x39] = ' ',                                   /* Space */
};

static const char text_shift[128] = {
    /* Hàng số */
    [0x02] = '!', [0x03] = '@', [0x04] = '#', [0x05] = '$', [0x06] = '%',
    [0x07] = '^', [0x08] = '&', [0x09] = '*', [0x0A] = '(', [0x0B] = ')',
    [0x0C] = '_', [0x0D] = '+', [0x0E] = '\b',

    /* Hàng Q W E R T Y */
    [0x10] = 'Q', [0x11] = 'W', [0x12] = 'E', [0x13] = 'R', [0x14] = 'T',
    [0x15] = 'Y', [0x16] = 'U', [0x17] = 'I', [0x18] = 'O', [0x19] = 'P',
    [0x1A] = '{', [0x1B] = '}',
    [0x1C] = '\n',                                  /* Enter */

    /* Hàng A S D F G H */
    [0x1E] = 'A', [0x1F] = 'S', [0x20] = 'D', [0x21] = 'F', [0x22] = 'G',
    [0x23] = 'H', [0x24] = 'J', [0x25] = 'K', [0x26] = 'L',
    [0x27] = ':', [0x28] = '"', [0x29] = '~',
    [0x2B] = '|',

    /* Hàng Z X C V B N M */
    [0x2C] = 'Z', [0x2D] = 'X', [0x2E] = 'C', [0x2F] = 'V', [0x30] = 'B',
    [0x31] = 'N', [0x32] = 'M',
    [0x33] = '<', [0x34] = '>', [0x35] = '?',

    [0x39] = ' ',                                   /* Space */
};

static bool shift = false;
static bool caplocks = false;
bool extended = false;

char getchar(void){
    while(true){   
        uint8_t bit = inb(0x64);
        if((bit & 1) == 0) continue; //chưa có phím ấn
        uint8_t scancode = inb(0x60);
        if((bit & 32) != 0){
            if(doc_goi(scancode) == 1) mouse_update();
            continue;
        }
        if(scancode == 0xE0){
            extended = true;
            continue;
        }

        if(extended){
            extended = false;
            int len_buf = get_length(buf);
            if(len_buf == 0) continue;
            if(scancode == 0x4B){
                if(cursor_idx > 0){
                    cursor_idx--;
                    set_cursor(get_row(), get_col() - 1);
                }
            }
            else if(scancode == 0x4D){
                if(cursor_idx < len_buf){
                    cursor_idx++;
                    set_cursor(get_row(), get_col() + 1);
                }
            }
            continue;
        }

        if(scancode == 0x2A || scancode == 0x36){
            shift = true;
            continue;
        }

        if(scancode == 0xAA || scancode == 0xB6){
            shift = false;
            continue;
        }

        if(scancode & 0x80) continue;

        else if(scancode == 0x3A){
            caplocks = !caplocks;
            continue;
        }
        
        bool is_letter = (scancode >= 0x10 && scancode <= 0x19)    // q..p
                      || (scancode >= 0x1E && scancode <= 0x26)    // a..l
                      || (scancode >= 0x2C && scancode <= 0x32);   // z..m

        bool upper = shift; 
        if(is_letter) upper = (shift != caplocks); 

        char c = upper ? text_shift[scancode] : text[scancode];

        if(c == 0) continue;
        return c;
    }
    return '\0';
}
