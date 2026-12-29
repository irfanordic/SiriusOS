#include "vga.h"
#include "io.h"

void kernel_main(void)
{
    vga_clear();
    vga_print("yo this is SiriusOS!\n");
    vga_print("Kernel Initializing......\n");

    vga_clear();

    vga_set_color(VGA_BLACK, VGA_LIGHT_CYAN);
    vga_print("[ DONE ] ");

    vga_set_color(VGA_BLACK, VGA_LIGHT_GREEN);
    vga_print("Kernel Initialized Successfully!\n");

    vga_set_color(VGA_BLACK, VGA_LIGHT_CYAN);
    vga_print("[ DONE ] ");

    vga_set_color(VGA_BLACK, VGA_LIGHT_GREEN);
    vga_print("VGA success!\n");

    vga_set_color(VGA_BLACK, VGA_WHITE);
    vga_print("Kernel running in protected mode\n");

    vga_set_color(VGA_BLACK, VGA_LIGHT_RED);
    vga_print("[FAIL] ");

    vga_set_color(VGA_BLACK, VGA_LIGHT_RED);
    vga_print("Keyboard driver pending\n");

    vga_set_color(VGA_BLACK, VGA_LIGHT_CYAN);
    vga_print("\nwendy@sirius:~$ ");

    uint16_t position = vga_get_cursor_position();

    if (position == 416)
    {
        vga_set_color(VGA_BLACK, VGA_LIGHT_CYAN);
        vga_print("[ DONE ] ");

        vga_set_color(VGA_BLACK, VGA_LIGHT_GREEN);
        vga_print("Cursor Read Successfully\n");
    }
    else
    {
        vga_set_color(VGA_BLACK, VGA_LIGHT_RED);
        vga_print("[FAIL] ");

        vga_set_color(VGA_BLACK, VGA_LIGHT_RED);
        vga_print("Cant Read Cursor Position\n");
    }

    while (1)
    {
        uint8_t status = inb(0x64);
        if (status & 1)
        {
            uint8_t scancode = inb(0x60);

            if (scancode == 0x1E)
            {
                vga_putchar('a');
            }

            if (scancode == 0x30)
            {
                vga_putchar('b');
            }

            if (scancode == 0x2E)
            {
                vga_putchar('c');
            }
        }
    }
}