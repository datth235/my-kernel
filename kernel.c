#include "vga.h"
#include <stdint.h>

struct info{
    uint32_t flags;
    uint32_t mem_lower;
    uint32_t mem_upper;
};

void kernel(uint32_t magic, struct info* multiboot_info){ /* tên khớp với "call kernel" trong boot.s */
    clear();
    print("Magic numbers: ");
    print_dec(magic);
    print("\n");
    if((multiboot_info->flags & 2) == 0){
        print("Can not read RAM!");
    }
    else{
        uint32_t ram = (1024 + multiboot_info->mem_upper) / 1024;
        print("RAM: ");
        print_dec(ram);
        print(" MB");
    }
}