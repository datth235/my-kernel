/* kernel.c – in lời chào ra màn hình */
#include "vga.h"
#include <stdint.h>


void kernel(void){ /* tên khớp với "call kernel" trong boot.s */
    clear();
    for(int i = 0; i < 75; i++){
        putchar('a');
    }
    print("anh dat dep trai\n");
    set_cursor(5, 3);
    print("nguyen thanh dat");
}