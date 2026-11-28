/* kernel.c – in lời chào ra màn hình */
#include "vga.h"
#include <stdint.h>


void kernel(void){ /* tên khớp với "call kernel" trong boot.s */
    clear();
    draw();
}