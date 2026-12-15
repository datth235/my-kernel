//& "C:\Program Files\qemu\qemu-system-i386.exe" -m 2048 -cdrom "\\wsl$\Ubuntu\home\asus\my-kernel\myos.iso"
#ifndef MOUSE_H
#define MOUSE_H
#include <stdint.h>

void mouse_init(void);
void mouse_test(void);
uint8_t doc_goi(uint8_t byte);
void mouse_update(void);
void mouse_thoat(void);
uint8_t mouse_bam_phai(void);
#endif