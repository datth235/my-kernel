# ===== Công cụ và cờ =====
CC      = gcc
AS      = as
LD      = ld
CFLAGS  = -m32 -ffreestanding -fno-pie -fno-stack-protector -O2 -Wall -Wextra
ASFLAGS = --32
LDFLAGS = -m elf_i386 -T linker.ld

# ===== Đích mặc định: gõ "make" là build ra ISO =====
all: myos.iso

boot.o: boot.s
	$(AS) $(ASFLAGS) boot.s -o boot.o

kstring.o: kstring.h kstring.c
	$(CC) $(CFLAGS) -c kstring.c -o kstring.o

vga.o: vga.h vga.c io.h
	$(CC)  $(CFLAGS) -c vga.c -o vga.o

keyboard.o: keyboard.h keyboard.c kstring.h vga.h io.h mouse.h
	$(CC) $(CFLAGS) -c keyboard.c -o keyboard.o

mouse.o: mouse.h mouse.c vga.h
	$(CC) $(CFLAGS) -c mouse.c -o mouse.o

kernel.o: kernel.c kstring.h vga.h keyboard.h io.h input.h mouse.h
	$(CC) $(CFLAGS) -c kernel.c -o kernel.o

input.o: input.h input.c mouse.h keyboard.h io.h
	$(CC) $(CFLAGS) -c input.c -o input.o

myos.bin: boot.o kstring.o vga.o keyboard.o mouse.o kernel.o input.o linker.ld
	$(LD) $(LDFLAGS) -o myos.bin boot.o kstring.o vga.o keyboard.o mouse.o kernel.o input.o

myos.iso: myos.bin isodir/boot/grub/grub.cfg
	cp myos.bin isodir/boot/myos.bin
	grub-mkrescue -o myos.iso isodir

# ===== Tiện ích =====
run: myos.iso
	qemu-system-i386 -m 2048 -cdrom myos.iso

clean:
	rm -f *.o myos.bin myos.iso isodir/boot/myos.bin

.PHONY: all run clean