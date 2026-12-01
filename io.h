/* io.h – giao tiếp với phần cứng qua I/O port (lệnh in/out của x86) */
#ifndef IO_H
#define IO_H

#include <stdint.h>

/*
 * outb: gửi 1 byte `value` ra cổng `port`.
 *   - value (uint8_t)  -> constraint "a"  -> GCC đặt vào AL
 *   - port  (uint16_t) -> constraint "Nd" -> cổng 0..255 thì viết thẳng số,
 *                                            lớn hơn thì GCC đặt vào DX
 *   - Không có output, nên phần output để trống ( : : )
 *   - Cú pháp AT&T: nguồn trước, đích sau  ->  outb %al, %dx
 */
static inline void outb(uint16_t port, uint8_t value){
    asm volatile("outb %0, %1"
                 :                          /* output: không có */
                 : "a"(value), "Nd"(port)); /* input : %0 = AL, %1 = DX/số */
}

/*
 * inb: đọc 1 byte từ cổng `port` và trả về.
 *   - Kết quả nằm trong AL -> constraint "=a" (output)
 *   - port giống outb
 *   - Cú pháp AT&T: nguồn (cổng) trước, đích (AL) sau  ->  inb %dx, %al
 */
static inline uint8_t inb(uint16_t port){
    uint8_t value;
    asm volatile("inb %1, %0"
                 : "=a"(value)              /* output: %0 = AL */
                 : "Nd"(port));             /* input : %1 = DX/số */
    return value;
}

#endif
