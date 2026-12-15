#include "vga.h"
#include "io.h"

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
/* con trỏ tới ô đầu tiên của màn hình */
static volatile uint16_t * const VGA = (uint16_t *) 0xB8000;
static uint8_t cur_row = 0;     /* dòng hiện tại   */
static uint8_t cur_col = 0;     /* cột hiện tại    */
static uint8_t cur_color_display = 0x17;  /* màu màn hình hiện tại    */
static uint8_t cur_color_char = 0x1F;
static uint8_t col_hist[VGA_HEIGHT];

uint8_t get_row(void){
    return cur_row;
}

uint8_t get_col(void){
    return cur_col;
}

static void scroll(void){
    for(int i = 0; i < VGA_HEIGHT - 1; i++){
        for(int j = 0; j < VGA_WIDTH; j++){
            *(VGA + (i * VGA_WIDTH + j)) = *(VGA + ((i + 1) * VGA_WIDTH + j));
        }
        col_hist[i] = col_hist[i + 1];
    }
    cur_row = VGA_HEIGHT - 1;
    col_hist[cur_row] = 0;
    for(int j = 0; j < VGA_WIDTH; j++){
        *(VGA + (cur_row * VGA_WIDTH + j)) = 0x20 | (cur_color_display << 8);
    }
    cur_col = 0;
}

static void update_cursor(void){
    uint16_t pos = cur_row * VGA_WIDTH + cur_col;

    outb(0x3D4, 0x0F);
    outb(0x3D5, pos & 0xFF);

    outb(0x3D4, 0x0E);
    outb(0x3D5, pos >> 8);
}

void clear(void){
    for(int r = 0; r < VGA_HEIGHT; r++){
        for(int c = 0; c < VGA_WIDTH; c++){
            *(VGA + (r * VGA_WIDTH + c)) = 0x20 | (cur_color_display << 8);
        }
        col_hist[r] = 0;
    }
    cur_row = 0;
    cur_col = 0;
    update_cursor();
}

void putchar(char c){
    if(c == '\b'){
        if(cur_row == 0 && cur_col == 0) return;
        if(cur_col == 0){
            cur_row--;
            cur_col = col_hist[cur_row];
            if(cur_col >= VGA_WIDTH) cur_col = VGA_WIDTH - 1;
        }
        else{
            cur_col--;
        }
        *(VGA + (cur_row * VGA_WIDTH + cur_col)) = 0x20 | (cur_color_display << 8);
        update_cursor();
        return;
    }
    if(c == '\n'){
        col_hist[cur_row] = cur_col;
        if(cur_row == VGA_HEIGHT - 1){
            scroll();
            update_cursor();
            return;
        }
        cur_row++;
        cur_col = 0;
        update_cursor();
        return;
    }
    *(VGA + (cur_row * VGA_WIDTH + cur_col)) = (uint8_t)c | (cur_color_char << 8);
    cur_col++;
    col_hist[cur_row] = cur_col;
    if(cur_col >= VGA_WIDTH){
        cur_row++;
        if(cur_row >= VGA_HEIGHT) scroll();
        cur_col = cur_col % VGA_WIDTH;
    }  
    update_cursor();
}

void print(const char* s){
    for(int i = 0; s[i] != '\0'; i++){
        putchar(*(s + i));
    }
}

void set_color(uint8_t color){
    cur_color_char = color;
}

void set_cursor(int row, int col){
    if(col < 0){
        col = VGA_WIDTH - 1;
        row--;
    }
    else if(col >= VGA_WIDTH){
        col = 0;
        row++;
    }
    cur_row = (row % VGA_HEIGHT + VGA_HEIGHT) % VGA_HEIGHT;
    cur_col = (col % VGA_WIDTH + VGA_WIDTH) % VGA_WIDTH;
    update_cursor();
}

void print_dec(uint32_t num){
    if(num == 0){
        putchar('0');
        return;
    }
    char text[20];
    int cnt = 1;
    while(num != 0){
        text[cnt] = num % 10 + '0';
        num /= 10;
        cnt++;
    }
    cnt--;
    while(cnt >= 1){
        putchar(text[cnt]);
        cnt--;
    }
}

void print_hex(uint32_t num){
    char hex[16];
    for(int i = 0; i < 16; i++){
        if(i < 10) hex[i] = i + '0';
        else hex[i] = 'A' + i - 10;
    }
    char text[20];
    int cnt = 1;
    while(num){
        text[cnt] = hex[num % 16];
        num /= 16;
        cnt++;
    }
    cnt--;
    print("0x");
    for(int i = cnt; i < 8; i++){
        putchar('0');
    }
    while(cnt >= 1){
        putchar(text[cnt]);
        cnt--;
    }
}

void dao_mau_o(int hang, int cot){
    uint16_t o = *(VGA + (hang * VGA_WIDTH + cot));   // đọc ô ra
    uint8_t chu = o & 0xFF;          // lấy 8 bit thấp: chữ
    uint8_t mau = o >> 8;            // lấy 8 bit cao: màu
    uint8_t nen   = mau >> 4;        // lấy 4 bit cao: màu nền
    uint8_t mau_chu = mau & 0x0F;    // lấy 4 bit thấp: màu chữ
    uint8_t mau_moi = (mau_chu << 4) | nen;// đổi nền chữ        
    *(VGA + (hang * VGA_WIDTH + cot)) = chu | (mau_moi << 8);   // ghi ô trở lại
}