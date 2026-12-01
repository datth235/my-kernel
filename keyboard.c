#include "keyboard.h"
#include "io.h"

/*
 * Bảng tra Scancode Set 1 (mã NHẤN phím) -> ký tự ASCII.
 *   - Chỉ số mảng = scancode, giá trị = ký tự.
 *   - Ô không được ghi (Esc, Ctrl, Shift, Alt, Caps Lock, F1..F10, ...) tự động = 0
 *     -> nghĩa là "phím này không in ra ký tự".
 *   - Tab (0x0F) và Backspace (0x0E) tạm để 0: putchar chưa biết xử lý '\t' và '\b'.
 */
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

char getchar(void){
    while(true){
        uint8_t check = inb(0x64);
        if(check & 1){
            uint8_t scancode = inb(0x60);
            if(scancode & 0x80) continue;
            return text[scancode];
        }
    }
    return '\0';
}
