#include "vga.h"
#include "keyboard.h"
#include <stdint.h>

struct info{
    uint32_t flags;
    uint32_t mem_lower;
    uint32_t mem_upper;
};

void kernel(struct info* multiboot_info){
    clear();
    if((multiboot_info->flags & 1) == 0){
        print("Can not read RAM!");
    }
    else{
        uint32_t ram = (1024 + multiboot_info->mem_upper) / 1024;
        print("RAM: ");
        print_dec(ram);
        print(" MiB");
    }
    print("\nWelcome to my kernel\n");
    print("Author: Nguyen Thanh Dat\nCo-author: Bui Viet Thai, Tran Xuan Kien\n");
    while(true){
        putchar(getchar());
    }
}