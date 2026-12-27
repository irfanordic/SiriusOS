#include "vga.h"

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
}