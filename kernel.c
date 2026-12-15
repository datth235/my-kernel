#include "vga.h"
#include "keyboard.h"
#include "io.h"
#include "kstring.h"
#include "mouse.h"
#include <stdint.h>
#include "input.h"

char buf[2001];

struct info{
    uint32_t flags;
    uint32_t mem_lower;
    uint32_t mem_upper;
};

int cursor_idx = 0;
static int len = 0;
static const uint8_t palette[] = {0x1F, 0x1E, 0x1B, 0x1A};
static uint8_t color_idx = 0;

static void print_ram_info(struct info *multiboot_info){
    if((multiboot_info->flags & 1) == 0){
        print("Can not read RAM!\n");
    }
    else{
        uint32_t ram = (1024 + multiboot_info->mem_upper) / 1024;
        print("RAM: ");
        print_dec(ram);
        print(" MiB\n");
    }
}

static void run_command(struct info *multiboot_info){
    if(len == 0) return;

    if(streq(buf, "help")){
        print("Commands: help, mem, about, echo <msg>, color, clear, reboot\n");
    }
    else if(streq(buf, "mem")){
        print_ram_info(multiboot_info);
    }
    else if(streq(buf, "about")){
        print("DTK Kernel - x86 32-bit (GRUB Multiboot)\n");
        print("Author: Nguyen Thanh Dat\n");
        print("Co-author: Bui Viet Thai, Tran Xuan Kien\n");
    }
    else if(streq(buf, "echo")){
        putchar('\n');
    }
    else if(starts_with(buf, "echo ")){
        print(buf + 5);
        putchar('\n');
    }
    else if(streq(buf, "color")){
        color_idx = (color_idx + 1) % 4;
        set_color(palette[color_idx]);
        print("Text color changed!\n");
    }
    else if (streq(buf, "mouse")){
        mouse_test();
    }
    else if (streq(buf, "chuot")){
        print("Chuot mode (right click to exit)\n");
        while (1){
            input_xu_ly();
            if(mouse_bam_phai() == 1) break;   
        }
        while (1){
            input_xu_ly();
            if(mouse_bam_phai() == 0) break;                  
        }
        mouse_thoat();                      
    }
    else if(streq(buf, "clear")){
        clear();
    }
    else if(streq(buf, "reboot")){
        print("Rebooting...\n");
        outb(0x64, 0xFE);
    }
    else{
        print("Unknown command: ");
        print(buf);
        print(" (type 'help')\n");
    }
}

void kernel(struct info* multiboot_info){
    clear();
    print_ram_info(multiboot_info);
    print("Welcome to my kernel\n");
    print("Author: Nguyen Thanh Dat\nCo-author: Bui Viet Thai, Tran Xuan Kien\n");
    print("Type 'help' for available commands.\n\n");
    mouse_init();
    print("DTK-kernel > ");
    buf[0] = '\0';
    while(true){
        char c = getchar();
        if(c == '\b'){
            if(cursor_idx > 0){
                for(int i = cursor_idx - 1; i < len - 1; i++){
                    buf[i] = buf[i + 1];
                }
                len--;
                cursor_idx--;
                buf[len] = '\0';
                putchar('\b');
                for(int i = cursor_idx; i < len; i++){
                    putchar(buf[i]);
                }
                putchar(' ');
                for(int i = cursor_idx; i <= len; i++){
                    set_cursor(get_row(), get_col() - 1);
                }
            }
            continue;
        }
        if(c == '\n'){
            while(cursor_idx < len){
                cursor_idx++;
                set_cursor(get_row(), get_col() + 1);
            }
            putchar('\n');
            buf[len] = '\0';
            run_command(multiboot_info);
            len = 0;
            cursor_idx = 0;
            buf[0] = '\0';
            print("DTK-kernel > ");
            continue;
        }
        if(len < 2000){
            for(int i = len; i > cursor_idx; i--){
                buf[i] = buf[i - 1];
            }
            buf[cursor_idx] = c;
            len++;
            cursor_idx++;
            buf[len] = '\0';
            putchar(c);
            for(int i = cursor_idx; i < len; i++){
                putchar(buf[i]);
            }
            for(int i = cursor_idx; i < len; i++){
                set_cursor(get_row(), get_col() - 1);
            }
        }
    }
}