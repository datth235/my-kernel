/* linker.ld – chỉ dẫn cho linker cách ghép kernel */
ENTRY(_start)                /* CPU bắt đầu chạy ở nhãn _start (trong boot.s) */

SECTIONS{
    . = 0x100000;            /* kernel bắt đầu nằm ở địa chỉ 1 MiB */

    .text ALIGN(4K):{
        *(.multiboot)        /* header của GRUB: đặt ĐẦU TIÊN */
        *(.text)             /* mã lệnh: _start, kernel() */
    }

    .rodata ALIGN(4K) : { *(.rodata*) }        /* chuỗi "Hello from my kernel" */
    .data   ALIGN(4K) : { *(.data) }           /* biến toàn cục có giá trị đầu */
    .bss    ALIGN(4K) : { *(COMMON) *(.bss) }  /* stack 16 KiB */
}