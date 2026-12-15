#include "mouse.h"
#include "vga.h"
#include "io.h" 

static uint8_t b1, b2, b3;
static uint8_t vi_tri = 0;
static int chuot_cot = 79;
static int chuot_hang = 24;
static int temp = 0;
static int vga_x = 0;
static int vga_y = 0;

static void cho_doc(void){
    while ((inb(0x64) & 1) == 0);
}

static void cho_gui(void){
    while ((inb(0x64) & 2) != 0);
}

static void gui_cho_chuot(uint8_t lenh){
    cho_gui();
    outb(0x64, 0xd4);
    cho_gui();
    outb(0x60, lenh);
}

static uint8_t doc_tra_loi(void){
    cho_doc();
    return inb(0x60);
}

uint8_t doc_goi(uint8_t byte){
    if(vi_tri == 0){
        if((byte & 8) == 0) return 0;     
        b1 = byte;
        vi_tri = 1;
        return 0;
    }
    else if(vi_tri == 1){
        b2 = byte;
        vi_tri = 2;
        return 0;
    }
    else{
        b3 = byte;
        vi_tri = 0;                      
        return 1;                        
    }
}

static void in_so(int n){
    if (n < 0){
        putchar('-');
        n = -n;
    }
    print_dec(n);
}

void mouse_update(void){
    if(temp != 0 ) dao_mau_o(chuot_hang, chuot_cot);
    int dx = b2;
    if((b1 & 16) != 0) dx = dx - 256;
    int dy = b3;
    if((b1 & 32) != 0) dy = dy - 256;
    vga_x = vga_x + dx;                  
    chuot_cot = chuot_cot + vga_x / 8;    
    vga_x = vga_x % 8;                    

    vga_y = vga_y + dy;
    chuot_hang = chuot_hang - vga_y / 16;  
    vga_y = vga_y % 16;
    if(chuot_cot < 0) chuot_cot = 0;
    if(chuot_cot > 79) chuot_cot = 79;
    if(chuot_hang < 0) chuot_hang = 0;
    if(chuot_hang > 24) chuot_hang = 24;
    dao_mau_o(chuot_hang, chuot_cot);
    temp = 1;
}

uint8_t mouse_bam_phai(void){
    if((b1 & 2) != 0) return 1;   
    return 0;
}

void mouse_thoat(void){
    vi_tri = 0;
    if(temp != 0) dao_mau_o(chuot_hang, chuot_cot);   
    temp = 0;                          
    b1 = 0;                          
}

void mouse_init(void){
    cho_gui();
    outb(0x64, 0xa8); // mở cho chuột
    gui_cho_chuot(0xf6); // đặt chế độ mặc định
    doc_tra_loi();
    gui_cho_chuot(0xf4); // bật chuột
    doc_tra_loi();
    print("Hello from mouse driver\n");
}

void mouse_test(void){
    print("Mouse mode (press any key to exit)\n");
    while (1){
        uint8_t bit = inb(0x64);
        if ((bit & 1) == 0) continue;
        if ((bit & 32) == 0){ // data từ phím
            uint8_t phim = inb(0x60);
            if((phim & 128) == 0) return;
            continue;
        }
        
        uint8_t data = inb(0x60);
        if(doc_goi(data) == 0) continue;
        if((b1 & 1) != 0) print("Left ");
        if((b1 & 2) != 0) print("Right ");
        if((b1 & 4) != 0) print("Middle ");
        int dx = b2;
        if((b1 & 16) != 0) dx = dx - 256;
        int dy = b3;
        if((b1 & 32) != 0) dy = dy - 256;
        print("dx = "); in_so(dx);
        print(" dy = "); in_so(dy);
        print("\n");
    }
}



