.PHONY: all run debug clean
all: run

boot.bin: boot.asm
	nasm -f bin boot.asm -o boot.bin

stage2.bin: stage2.asm
	nasm -f bin stage2.asm -o stage2.bin

os.img: boot.bin stage2.bin
	cat boot.bin stage2.bin > os.img

run: os.img
	qemu-system-i386 -drive format=raw,file=os.img


debug: os.img
	qemu-system-i386 -S -s -drive format=raw,file=os.img


clean:
	rm -f boot.bin stage2.bin os.img
