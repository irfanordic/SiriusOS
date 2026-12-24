
unsigned short vga_entry(unsigned char character, unsigned char color)
{
    unsigned short shifted = color << 8;
    unsigned short result = shifted | character;
    return result;
}

void kernel_main(void)
{
    volatile unsigned short *video = (volatile unsigned short *)0xb8000;

    unsigned char text[] = {'K', 'E', 'R', 'N', 'E', 'L'};
    unsigned char color[] = {0x0c, 0x06, 0x0e, 0x0a, 0x09, 0x01};

    for (unsigned int i = 0; i < sizeof(text); i++)
    {
        video[i] = vga_entry(text[i], color[i]);
    }
}