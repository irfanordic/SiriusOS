#include "vga.h"

static volatile uint16_t *video = (volatile uint16_t *)VGA_MEMORY;

unsigned short vga_entry(unsigned char character, unsigned char color)
{
    unsigned short shifted = color << 8;
    unsigned short result = shifted | character;
    return result;
}

void vga_clear(void)
{
    for (unsigned int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++)
    {
        video[i] = vga_entry(' ', 0x07);
    }
}
