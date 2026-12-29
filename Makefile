CC = gcc
ASM = nasm
LD = ld
OBJCOPY = objcopy

CFLAGS = -m32 -ffreestanding -fno-pie -fno-stack-protector -Os -Wall -Wextra
.PHONY: all run debug clean
all: run


boot.bin: boot.asm kernel.bin
	sectors=$$(( ($$(stat -c%s kernel.bin) + 511) / 512 )); \
	$(ASM) -f bin -DKERNEL_SECTORS=$$sectors boot.asm -o boot.bin
	

stage2.o: stage2.asm
	$(ASM) -f elf32 stage2.asm -o stage2.o
	

kernel.o: kernel.c vga.h io.h
	$(CC) $(CFLAGS) -c kernel.c -o kernel.o 

kernel.elf: stage2.o kernel.o linker.ld vga.o

	$(LD) -m elf_i386 -T linker.ld stage2.o kernel.o -o kernel.elf vga.o
	

kernel.bin: kernel.elf
	$(OBJCOPY) -O binary kernel.elf kernel.bin
	

os.img: boot.bin kernel.bin
	cat boot.bin kernel.bin > os.img
	truncate -s %512 os.img

vga.o: vga.c vga.h io.h
	$(CC) $(CFLAGS) -c vga.c -o vga.o

	

run: os.img
	qemu-system-i386 -drive format=raw,file=os.img


debug: os.img
	qemu-system-i386 -S -s -drive format=raw,file=os.img


clean:
	rm -f boot.bin stage2.o kernel.o kernel.elf kernel.bin os.img vga.o
