/* boot.s – phần 1: Multiboot header */
/*
boot.s
├── .multiboot  (phần 1)  DỮ LIỆU cho GRUB đọc     → "tôi là kernel hợp lệ"
├── .bss        (phần 2)  VÙNG NHỚ TRỐNG             → chỗ làm stack
└── .text       (phần 3)  MÃ LỆNH CPU chạy           → việc đầu tiên kernel làm
*/
.set MB_MAGIC, 0x1BADB002
.set MB_FLAGS,    0x00000003
.set MB_CHECKSUM, -(MB_MAGIC + MB_FLAGS)

.section .multiboot
.align 4
.long MB_MAGIC
.long MB_FLAGS
.long MB_CHECKSUM

/* boot.s – phần 2: dành vùng nhớ cho stack */
/*
Địa chỉ cao   stack_top    ───┐
                              │ 16 KiB, sẽ dùng làm stack
Địa chỉ thấp  stack_bottom ───┘
*/
.section .bss
.align 16
stack_bottom:
.skip 16384      /*Xin cấp 1 mảnh RAM 16KiB*/
stack_top:      /*địa chỉ bắt đầu chia hết cho 16 (gcc yêu cầu)*/

/* boot.s – phần 3: điểm vào của kernel */
.section .text
.global _start
.type _start, @function
_start:
    mov $stack_top, %esp
    push %ebx
    push %eax 
    call kernel         

    cli
1:  hlt
    jmp 1b
    