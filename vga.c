#include "vga.h"
#include "io.h"

static volatile uint16_t *video = (volatile uint16_t *)VGA_MEMORY;

static uint32_t row = 0;
static uint32_t column = 0;
static uint8_t current_color = 0x07;

void vga_set_color(enum vga_color background, enum vga_color foreground)
{
    current_color = (background << 4) | foreground;
}

uint16_t vga_entry(uint8_t character, uint8_t color)
{
    unsigned short shifted = color << 8;
    unsigned short result = shifted | character;
    return result;
}

static void vga_update_cursor(void)
{
    uint16_t position = row * VGA_WIDTH + column;

    // Select cursor low-byte register
    outb(0x3D4, 0x0F);

    // Send low byte
    outb(0x3D5, position & 0xFF);

    // Select cursor high-byte register
    outb(0x3D4, 0x0E);

    // Send high byte
    outb(0x3D5, (position >> 8) & 0xFF);
}

void vga_clear(void)
{
    for (unsigned int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++)
    {
        video[i] = vga_entry(' ', current_color);
    }
    row = 0;
    column = 0;

    vga_update_cursor();
}

static void vga_scroll(void)
{
    for (uint32_t i = 0;
         i < VGA_WIDTH * (VGA_HEIGHT - 1);
         i++)
    {
        video[i] = video[i + VGA_WIDTH];
    }

    for (uint32_t i = VGA_WIDTH * (VGA_HEIGHT - 1);
         i < VGA_WIDTH * VGA_HEIGHT;
         i++)
    {
        video[i] = vga_entry(' ', current_color);
    }

    row = VGA_HEIGHT - 1;
    column = 0;
}

void vga_putchar(char character)
{
    if (character == '\n')
    {
        column = 0;
        row++;
    }
    else
    {
        uint32_t index = row * VGA_WIDTH + column;

        video[index] = vga_entry(character, current_color);

        column++;

        if (column >= VGA_WIDTH)
        {
            column = 0;
            row++;
        }
    }

    if (row >= VGA_HEIGHT)
    {
        vga_scroll();
    }

    vga_update_cursor();
}

uint16_t vga_get_cursor_position(void)
{
    outb(0x3D4, 0x0F);
    uint8_t low = inb(0x3D5);

    outb(0x3D4, 0x0E);
    uint8_t high = inb(0x3D5);

    return (high << 8) | low;
}

void vga_disable_cursor(void)
{
    outb(0x3D4, 0x0A);

    uint8_t value = inb(0x3D5);

    value = value | (1 << 5);

    outb(0x3D5, value);
}

void vga_enable_cursor(void)
{
    outb(0x3D4, 0x0A);

    uint8_t value = inb(0x3D5);

    value = value & ~(1 << 5);

    outb(0x3D5, value);
}

void vga_print(const char *text)
{
    uint32_t i = 0;

    while (text[i] != '\0')
    {
        vga_putchar(text[i]);
        i++;
    }
}