#ifndef VGA_H
#define VGA_H

#include <stdint.h>

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_MEMORY 0xB8000

uint16_t vga_entry(uint8_t character, uint8_t color);
void vga_clear(void);

#endif