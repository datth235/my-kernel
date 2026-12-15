# My kernel

Kernel đơn giản viết bằng C và Assembly x86 (32 bit), khởi động bằng GRUB
theo chuẩn Multiboot. Dự án phục vụ việc học môn Hệ điều hành.

## Tính năng (v0.1.0)

- Khởi động qua GRUB theo chuẩn Multiboot
- Tự dựng stack 16 KiB và chuyển vào code C
- Driver màn hình VGA chế độ văn bản 80x25: xóa màn hình, đổi màu, banner

## Yêu cầu

- Linux (hoặc WSL)
- gcc (hỗ trợ -m32), binutils (as, ld), make
- grub-mkrescue, xorriso
- qemu-system-i386

## Build và chạy

    make        # build ra myos.iso
    make run    # chạy bằng QEMU
    make clean  # xóa file build

## Cấu trúc thư mục

| File        | Vai trò |
|-------------|---------|
| boot.s      | Multiboot header, stack, điểm vào _start |
| linker.ld   | Đặt kernel tại 1 MiB, thứ tự các section |
| kernel.c    | Hàm kernel(), điểm vào phía C |
| vga.h/.c    | Driver màn hình VGA |
| Makefile    | Build kernel và ISO |

## Tài liệu tham khảo

- Multiboot Specification 0.6.96 (GNU GRUB)
- Silberschatz, Galvin, Gagne, Operating System Concepts, 10th ed.

# Authors
1. Nguyen Thanh Dat 
2. Bui Viet Thai 
3. Tran Xuan Kien