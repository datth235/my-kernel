#include "vga.h"
#include "keyboard.h"
#include <stdint.h>

struct info{
    uint32_t flags;
    uint32_t mem_lower;
    uint32_t mem_upper;
};

void kernel(struct info* multiboot_info){ /* tên khớp với "call kernel" trong boot.s */
    clear();
    if((multiboot_info->flags & 1) == 0){
        print("Can not read RAM!");
    }
    else{
        uint32_t ram = (1024 + multiboot_info->mem_upper) / 1024;
        print("RAM: ");
        print_dec(ram);
        print(" MB");
    }
    print("\nWelcome to my kernel\n");
    while(true){
        putchar(getchar());
    }
}